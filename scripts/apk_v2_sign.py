#!/usr/bin/env python3
"""Page-align uncompressed ZIP entries and sign an Android APK with v2 + v3 schemes."""

import datetime
import hashlib
import os
import struct
import sys
import zipfile
from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import padding, rsa
from cryptography.x509.oid import NameOID

APK_SIG_V2_ID = 0x7109871A
APK_SIG_V3_ID = 0xF05368C0
VERITY_PADDING_ID = 0x42726577
SIG_ALG_RSA_PKCS1_SHA256 = 0x0103
ANDROID_V3_MIN_SDK = 28
ANDROID_V3_MAX_SDK = 0x7FFFFFFF


def lp(data: bytes) -> bytes:
    """Length-prefix a byte buffer with uint32 little-endian."""
    return struct.pack("<I", len(data)) + data


def compute_apk_digest(sec1: bytes, sec3: bytes, sec4_patched: bytes) -> bytes:
    """Compute APK Signing Scheme v2/v3 1MB-chunked SHA-256 content digest."""
    chunk_digests = []
    for section in (sec1, sec3, sec4_patched):
        if len(section) == 0:
            continue
        for off in range(0, len(section), 1048576):
            chunk = section[off : off + 1048576]
            chunk_digests.append(
                hashlib.sha256(b"\xa5" + struct.pack("<I", len(chunk)) + chunk).digest()
            )
    return hashlib.sha256(
        b"\x5a" + struct.pack("<I", len(chunk_digests)) + b"".join(chunk_digests)
    ).digest()


def rebuild_aligned_zip(src_apk: str, align_bytes: int = 4096) -> tuple[bytes, bytes, bytes]:
    """Rebuild ZIP without data descriptors and align stored entries to align_bytes."""
    sec1_parts = []
    cd_records = []
    offset = 0

    with zipfile.ZipFile(src_apk, "r") as zin:
        # Put uncompressed entries (resources.arsc) first, manifest/others after.
        infos = sorted(
            zin.infolist(),
            key=lambda i: (i.compress_type != zipfile.ZIP_STORED, i.filename != "resources.arsc", i.filename),
        )
        for info in infos:
            raw_data = zin.open(info.filename, "r").read()
            name_bytes = info.filename.encode("utf-8")
            comp_type = info.compress_type
            if comp_type == zipfile.ZIP_STORED:
                payload = raw_data
                crc = zipfile.crc32(raw_data) & 0xFFFFFFFF
                uncomp_size = len(raw_data)
                comp_size = len(raw_data)
                base_data_off = offset + 30 + len(name_bytes)
                pad_len = (align_bytes - (base_data_off % align_bytes)) % align_bytes
                extra = b"\x00" * pad_len
            else:
                import zlib

                comp_obj = zlib.compressobj(level=9, wbits=-15)
                payload = comp_obj.compress(raw_data) + comp_obj.flush()
                crc = zipfile.crc32(raw_data) & 0xFFFFFFFF
                uncomp_size = len(raw_data)
                comp_size = len(payload)
                extra = b""

            dos_time = (info.date_time[3] << 11) | (info.date_time[4] << 5) | (info.date_time[5] // 2)
            dos_date = ((info.date_time[0] - 1980) << 9) | (info.date_time[1] << 5) | info.date_time[2]
            ver_need = 20
            flags = 0

            lfh = struct.pack(
                "<I5H3I2H",
                0x04034B50,
                ver_need,
                flags,
                comp_type,
                dos_time,
                dos_date,
                crc,
                comp_size,
                uncomp_size,
                len(name_bytes),
                len(extra),
            )
            sec1_parts.append(lfh + name_bytes + extra + payload)

            cdh = struct.pack(
                "<I6H3I5H2I",
                0x02014B50,
                (3 << 8) | 20,
                ver_need,
                flags,
                comp_type,
                dos_time,
                dos_date,
                crc,
                comp_size,
                uncomp_size,
                len(name_bytes),
                0,  # CD extra
                0,  # comment
                0,  # disk start
                0,  # internal attrs
                info.external_attr,
                offset,
            )
            cd_records.append(cdh + name_bytes)
            offset += len(lfh) + len(name_bytes) + len(extra) + len(payload)

    sec1 = b"".join(sec1_parts)
    sec3 = b"".join(cd_records)
    eocd = struct.pack(
        "<I4H2IH",
        0x06054B50,
        0,
        0,
        len(cd_records),
        len(cd_records),
        len(sec3),
        len(sec1),
        0,
    )
    return sec1, sec3, eocd


def generate_signing_material():
    """Generate deterministic RSA-2048 key and self-signed X.509 certificate."""
    key = rsa.generate_private_key(public_exponent=65537, key_size=2048)
    subject = issuer = x509.Name(
        [
            x509.NameAttribute(NameOID.COUNTRY_NAME, "US"),
            x509.NameAttribute(NameOID.ORGANIZATION_NAME, "Lunaris KSU Kebab"),
            x509.NameAttribute(NameOID.COMMON_NAME, "WifiDualBandKebab"),
        ]
    )
    now = datetime.datetime(2025, 1, 1, tzinfo=datetime.timezone.utc)
    cert = (
        x509.CertificateBuilder()
        .subject_name(subject)
        .issuer_name(issuer)
        .public_key(key.public_key())
        .serial_number(x509.random_serial_number())
        .not_valid_before(now)
        .not_valid_after(now + datetime.timedelta(days=365 * 30))
        .sign(key, hashes.SHA256())
    )
    cert_der = cert.public_bytes(serialization.Encoding.DER)
    pubkey_der = key.public_key().public_bytes(
        serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo
    )
    return key, cert_der, pubkey_der


def build_v2_v3_block(digest: bytes, key, cert_der: bytes, pubkey_der: bytes) -> bytes:
    """Build APK Signing Block with v2, v3, and 4KB-aligned padding."""
    digests_field = lp(lp(struct.pack("<I", SIG_ALG_RSA_PKCS1_SHA256) + lp(digest)))
    certs_field = lp(lp(cert_der))

    # v2 signed data + signer
    v2_signed_data = digests_field + certs_field + lp(b"")
    v2_sig = key.sign(v2_signed_data, padding.PKCS1v15(), hashes.SHA256())
    v2_sigs = lp(lp(struct.pack("<I", SIG_ALG_RSA_PKCS1_SHA256) + lp(v2_sig)))
    v2_signer = lp(lp(v2_signed_data) + v2_sigs + lp(pubkey_der))
    v2_val = lp(v2_signer)

    # v3 signed data + signer
    v3_signed_data = (
        digests_field
        + certs_field
        + struct.pack("<II", ANDROID_V3_MIN_SDK, ANDROID_V3_MAX_SDK)
        + lp(b"")
    )
    v3_sig = key.sign(v3_signed_data, padding.PKCS1v15(), hashes.SHA256())
    v3_sigs = lp(lp(struct.pack("<I", SIG_ALG_RSA_PKCS1_SHA256) + lp(v3_sig)))
    v3_signer = lp(
        lp(v3_signed_data)
        + struct.pack("<II", ANDROID_V3_MIN_SDK, ANDROID_V3_MAX_SDK)
        + v3_sigs
        + lp(pubkey_der)
    )
    v3_val = lp(v3_signer)

    def make_pair(pid: int, val: bytes) -> bytes:
        return struct.pack("<QI", 4 + len(val), pid) + val

    pairs = make_pair(APK_SIG_V2_ID, v2_val) + make_pair(APK_SIG_V3_ID, v3_val)
    # Pad signing block total size to multiple of 4096 bytes using Verity padding block (0x42726577)
    base_len = 8 + len(pairs) + 8 + 16
    rem = (4096 - (base_len % 4096)) % 4096
    if rem != 0:
        if rem < 12:
            rem += 4096
        pairs += make_pair(VERITY_PADDING_ID, b"\x00" * (rem - 12))

    size_of_block = len(pairs) + 8 + 16
    return (
        struct.pack("<Q", size_of_block)
        + pairs
        + struct.pack("<Q", size_of_block)
        + b"APK Sig Block 42"
    )


def sign_apk(src_apk: str, dst_apk: str) -> None:
    sec1, sec3, eocd_base = rebuild_aligned_zip(src_apk, align_bytes=4096)
    eocd_for_digest = bytearray(eocd_base)
    struct.pack_into("<I", eocd_for_digest, 16, len(sec1))
    digest = compute_apk_digest(sec1, sec3, bytes(eocd_for_digest))

    key, cert_der, pubkey_der = generate_signing_material()
    sig_block = build_v2_v3_block(digest, key, cert_der, pubkey_der)

    final_cd_off = len(sec1) + len(sig_block)
    eocd_final = bytearray(eocd_base)
    struct.pack_into("<I", eocd_final, 16, final_cd_off)

    os.makedirs(os.path.dirname(os.path.abspath(dst_apk)), exist_ok=True)
    with open(dst_apk, "wb") as f:
        f.write(sec1)
        f.write(sig_block)
        f.write(sec3)
        f.write(bytes(eocd_final))


if __name__ == "__main__":
    sign_apk(sys.argv[1], sys.argv[2])

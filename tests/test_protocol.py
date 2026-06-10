from __future__ import annotations

FRAME_MAGIC_H = 0xD7
FRAME_MAGIC_L = 0x4E
FRAME_VER = 0x01
FRAME_SIZE = 16

def crc16_ccitt(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc

def encode_record(dev_id: int, rec_id: int, event: int, value: int, ts: int, flags: int = 0) -> bytes:
    frame = bytearray(FRAME_SIZE)
    frame[0] = FRAME_MAGIC_H
    frame[1] = FRAME_MAGIC_L
    frame[2] = FRAME_VER
    frame[3] = dev_id & 0xFF
    frame[4:6] = rec_id.to_bytes(2, "big")
    frame[6] = event & 0xFF
    frame[7:9] = (value & 0xFFFF).to_bytes(2, "big")
    frame[9:13] = ts.to_bytes(4, "big")
    frame[13] = flags & 0xFF
    crc = crc16_ccitt(frame[:14])
    frame[14:16] = crc.to_bytes(2, "big")
    return bytes(frame)

def decode_record(frame: bytes) -> dict:
    assert len(frame) == FRAME_SIZE
    assert frame[0] == FRAME_MAGIC_H and frame[1] == FRAME_MAGIC_L
    assert frame[2] == FRAME_VER
    got = int.from_bytes(frame[14:16], "big")
    calc = crc16_ccitt(frame[:14])
    assert got == calc, (got, calc)
    value_raw = int.from_bytes(frame[7:9], "big")
    if value_raw >= 0x8000:
        value_raw -= 0x10000
    return {
        "dev_id": frame[3],
        "rec_id": int.from_bytes(frame[4:6], "big"),
        "event": frame[6],
        "value": value_raw,
        "ts": int.from_bytes(frame[9:13], "big"),
        "flags": frame[13],
    }

def test_protocol_roundtrip():
    frame = encode_record(dev_id=3, rec_id=1024, event=2, value=275, ts=1830, flags=1)
    rec = decode_record(frame)
    assert rec == {"dev_id": 3, "rec_id": 1024, "event": 2, "value": 275, "ts": 1830, "flags": 1}

if __name__ == "__main__":
    frame = encode_record(dev_id=3, rec_id=1024, event=2, value=275, ts=1830, flags=1)
    print("frame hex:", frame.hex(" "))
    print("decoded:", decode_record(frame))

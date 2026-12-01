#ifndef ETC_COMPRESSOR_H
#define ETC_COMPRESSOR_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

using namespace godot;

class EtcCompressor : public RefCounted {
	GDCLASS(EtcCompressor, RefCounted);

protected:
	static void _bind_methods();

public:
	// Encodes width * height * 4 RGBA8 bytes into ETC2 RGBA8 blocks (width * height bytes).
	PackedByteArray compress_rgba8_to_etc2_rgba8(const PackedByteArray &p_rgba, int p_width, int p_height);

	// Uses DXT/S3TC on Windows and ETC2 on Android.
	PackedByteArray compress_rgba8(const PackedByteArray &p_rgba, int p_width, int p_height);
};

#endif // ETC_COMPRESSOR_H
#include "etc_compressor.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// Include the relevant etcpak headers here once you inspect thirdparty/etcpak/
// e.g. #include "BlockData.hpp" / ProcessRGB.hpp / etc.

void EtcCompressor::_bind_methods() {
	ClassDB::bind_method(
		D_METHOD("compress_rgba8_to_etc2_rgba8", "rgba_data", "width", "height"),
		&EtcCompressor::compress_rgba8_to_etc2_rgba8
	);
}

PackedByteArray EtcCompressor::compress_rgba8_to_etc2_rgba8(const PackedByteArray &p_rgba, int p_width, int p_height) {
	PackedByteArray out;

	if (p_width <= 0 || p_height <= 0) {
		UtilityFunctions::push_error("EtcCompressor: width and height must be positive.");
		return out;
	}

	// ETC2 operates on 4x4 texel blocks; pad dimensions if not multiples of 4 if needed.
	if ((p_width % 4) != 0 || (p_height % 4) != 0) {
		UtilityFunctions::push_warning("EtcCompressor: width and height should be multiples of 4.");
	}

	const int64_t expected_input_bytes = static_cast<int64_t>(p_width) * static_cast<int64_t>(p_height) * 4;
	if (p_rgba.size() != expected_input_bytes) {
		UtilityFunctions::push_error("EtcCompressor: RGBA8 buffer size does not match width * height * 4.");
		return out;
	}

	// ETC2 RGBA8 uses 16 bytes per 4x4 block => 1 byte per pixel (width * height).
	const int64_t output_bytes = static_cast<int64_t>(p_width) * static_cast<int64_t>(p_height);
	out.resize(output_bytes);

	const uint8_t *src = p_rgba.ptr();
	uint8_t *dst = out.ptrw();

	// Call etcpak's ETC2 RGBA encoding routine here, passing src, dst, p_width, p_height.
	(void)src;
	(void)dst;

	return out;
}
#include "etc_compressor.h"

#include <cstdint>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// Include your etcpak headers from thirdparty/etcpak/ here, e.g.:
// #include "ProcessRGB.hpp"
// #include "BlockData.hpp"

void EtcCompressor::_bind_methods() {
	ClassDB::bind_method(
		D_METHOD("compress_rgba8_to_etc2_rgba8", "rgba_data", "width", "height"),
		&EtcCompressor::compress_rgba8_to_etc2_rgba8
	);
	ClassDB::bind_method(
		D_METHOD("compress_rgba8", "rgba_data", "width", "height"),
		&EtcCompressor::compress_rgba8
	);
}

PackedByteArray EtcCompressor::compress_rgba8_to_etc2_rgba8(const PackedByteArray &p_rgba, int p_width, int p_height) {
	PackedByteArray out;

	if (p_width <= 0 || p_height <= 0) {
		UtilityFunctions::push_error("EtcCompressor: width and height must be positive.");
		return out;
	}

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

	// TODO: Replace with your etcpak ETC2 RGBA8 encoder call over (src, dst, p_width, p_height).
	(void)src;
	(void)dst;

	return out;
}

PackedByteArray EtcCompressor::compress_rgba8(const PackedByteArray &p_rgba, int p_width, int p_height) {
#if defined(_WIN32)
	// Windows: DXT / S3TC (BC3/DXT5 is 16 bytes per 4x4 block = width * height bytes; BC1/DXT1 is 8 bytes per 4x4 block).
	if (p_width <= 0 || p_height <= 0) {
		UtilityFunctions::push_error("EtcCompressor: width and height must be positive.");
		return PackedByteArray();
	}
	const int64_t expected_input_bytes = static_cast<int64_t>(p_width) * static_cast<int64_t>(p_height) * 4;
	if (p_rgba.size() != expected_input_bytes) {
		UtilityFunctions::push_error("EtcCompressor: RGBA8 buffer size does not match width * height * 4.");
		return PackedByteArray();
	}

	PackedByteArray out;
	out.resize(static_cast<int64_t>(p_width) * static_cast<int64_t>(p_height));
	const uint8_t *src = p_rgba.ptr();
	uint8_t *dst = out.ptrw();

	// TODO: Call your DXT/S3TC encoder here.
	(void)src;
	(void)dst;
	return out;

#elif defined(__ANDROID__)
	return compress_rgba8_to_etc2_rgba8(p_rgba, p_width, p_height);
#else
	UtilityFunctions::push_error("EtcCompressor: unsupported platform.");
	return PackedByteArray();
#endif
}
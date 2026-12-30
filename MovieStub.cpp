// Substitui MovieLib.cpp enquanto não há FFmpeg para arm64
#include "Generated/Scripts.hpp"

namespace CppProject
{
	RealType lib_movie_init() { return 0; }
	RealType lib_movie_audio_file_decode(StringType, StringType) { return -1; }
	RealType lib_movie_set(RealType, RealType, RealType, RealType, RealType) { return -1; }
	RealType lib_movie_start(StringType, StringType) { return -1; }
	RealType lib_movie_audio_file_add(StringType) { return -1; }
	RealType lib_movie_audio_sound_add(RealType, RealType, RealType, RealType, RealType, RealType) { return -1; }
	RealType lib_movie_frame(StringType) { return -1; }
	RealType lib_movie_done() { return 0; }
}

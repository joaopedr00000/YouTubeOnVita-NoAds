#pragma once

#include <stdint.h>

namespace ytv {
constexpr int kBoostStep = 5;
constexpr int kMaxBoost = 30;

inline int limit_boost(int percent) {
  return percent < 0 ? 0 : percent > kMaxBoost ? kMaxBoost : percent;
}

struct PlaybackGain {
  int port;
  int extra_q15;
};

// Use the device volume control up to 0 dB. Only the excess needs software
// gain, so quiet playback keeps its original dynamic range.
inline PlaybackGain playback_gain(double player, int media, int boost, int unity) {
  const double base = player * unity * media / 100.0;
  const double level = base * (100 + limit_boost(boost)) / 100.0;
  if (level <= unity) return {static_cast<int>(level), 0};
  return {unity, static_cast<int>((level / unity - 1.0) * 32768 + 0.5)};
}

// Scale signed stereo samples in place. Above 75% of full scale, taper the
// added gain to zero at the rail so peaks stay ordered and cannot wrap.
inline void boost_pcm(int16_t* samples, int count, int extra_q15) {
  if (!extra_q15) return;
  for (int i = 0; i < count; ++i) {
    const int s = samples[i];
    const int magnitude = s < 0 ? -s : s;
    const int room = (s < 0 ? 32768 : 32767) - magnitude;
    const int weight = magnitude < 3 * room ? magnitude : 3 * room;
    const int added = (weight * extra_q15 + 16384) >> 15;
    samples[i] = static_cast<int16_t>(s < 0 ? s - added : s + added);
  }
}
}  // namespace ytv

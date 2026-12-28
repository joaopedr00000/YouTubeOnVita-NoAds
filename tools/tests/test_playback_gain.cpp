#include "../../experiments/cobalt/vita/playback_gain.h"
#include <cassert>
#include <cstdio>

int main() {
  constexpr int unity = 32768;
  assert(ytv::limit_boost(-5) == 0 && ytv::limit_boost(35) == 30);
  for (int boost = 0; boost <= 30; boost += 5) {
    const auto gain = ytv::playback_gain(1, 100, boost, unity);
    assert(gain.port == unity);
    assert(ytv::playback_gain(0, 100, boost, unity).port == 0);
    assert(ytv::playback_gain(1, 0, boost, unity).port == 0);
    const auto half = ytv::playback_gain(1, 50, boost, unity);
    assert(half.port == unity * (100 + boost) / 200 && !half.extra_q15);
    int16_t pair[] = {-10000, 10000};
    ytv::boost_pcm(pair, 2, gain.extra_q15);
    assert(pair[1] == 10000 + boost * 100 && pair[0] == -pair[1]);
    int previous = -32768;
    for (int input = -32768; input <= 32767; ++input) {
      int16_t sample = static_cast<int16_t>(input);
      ytv::boost_pcm(&sample, 1, gain.extra_q15);
      assert(sample >= previous);
      assert(input < 0 ? sample <= input : sample >= input);
      if (!boost || !input) assert(sample == input);
      previous = sample;
    }
  }
  puts("PASS: all 65536 PCM values at seven boost levels, mute and port gain");
}

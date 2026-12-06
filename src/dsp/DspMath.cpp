#include <dsp/DspMath.h>
#include <algorithm>
#include <cmath>
#include <complex>

namespace dsp {

    std::vector<double> makeHann(int N) {
        std::vector<double> hann(N);
        double hannSum = 0;
        for (int i = 0; i < N; i++) {
            hann[i] = 0.5 * (1 - std::cos(2 * M_PI * i / (N - 1)));
            hannSum += hann[i];
        }
        return hann;
    }


}
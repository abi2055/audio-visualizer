#include <dsp/DspMath.h>
#include <algorithm>
#include <cmath>
#include <complex>

namespace dsp {

    std::vector<double> makeHann(int N) {
        std::vector<double> hann(N);
        for (int i = 0; i < N; i++) {
            hann[i] = 0.5 * (1 - std::cos(2 * M_PI * i / (N - 1)));
        }
        return hann;
    }

    double sum(const std::vector<double>& v) {
        // taking in the hann window add everything up
        double total = 0;
        for (size_t i = 0; i < v.size(); i++){
            total += v[i];
        }
        return total;
    }

    double dftMagnitude(const std::vector<double>& x, int k) {
        // x are the samples that are already windowed 
        const int N = static_cast<int>(x.size());
        std::complex<double> total(0.0, 0.0);
        // blank variable

        for (int n = 0; n < N; n++) {
            total += x[n] * std::polar(1.0, -2.0 * M_PI * k * n / N); 
        }

        return std::abs(total);
    }

}
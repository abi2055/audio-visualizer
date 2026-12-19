// This runs the dsp math we created on a fake signal

#include <cmath>
// includes things like sin and cos
#include <cstdio>
// includes things like printf
#include <vector>

#include "Config.h"
#include "dsp/DspMath.h"

int main(){
    const int N = config::N;
    const double fs = config::fs;
    const double freq = 1000;
    const double floordb = config::floorDb;

    std::vector<double> hann = dsp::makeHann(N);
    double hannSum = dsp::sum(hann);
    std::vector<double> samples(N), in(N);

    // fake expected signal, only 3 frames for test
    for (int frame = 0; frame < 3; frame++) {

        // capture samples
        for (int n = 0; n < N; n++) {
            int t = frame * N + n;
            samples[n] = std::sin(2.0 * M_PI * freq * t / fs);
        }

        // Windowing 
        for (int n = 0; n < N; n++) {
            in[n] = samples[n] * hann[n];
        }        

        std::printf("frame %d\n", frame);
        int bins[] = {5, 19, 20, 21, 22, 23, 50};
        // not using every bin, just a select few to test if the windowing is working
        for (int k : bins) {
            double amp = 2.0 * dsp::dftMagnitude(in, k) / hannSum;
            double height = dsp::toHeight(amp, floordb);
            std::printf("  bin %2d  %7.1f Hz  amp %.4f  height %.2f\n", k, k * fs / N, amp, height);
        }

    // checks
    double peakAmp = 2.0 * dsp::dftMagnitude(in, 21) / hannSum;
    double farAmp  = 2.0 * dsp::dftMagnitude(in, 50) / hannSum;
    bool ok = true;
    if (peakAmp < 0.85 || peakAmp > 1.0) { std::printf("FAIL: peak amp %.3f\n", peakAmp); ok = false; }
    if (farAmp > 0.001)                  { std::printf("FAIL: leakage at bin 50 %.5f\n", farAmp); ok = false; }
    std::printf(ok ? "ALL CHECKS PASSED\n" : "SOME CHECKS FAILED\n");
    return ok ? 0 : 1;

    }


    return 0;
}


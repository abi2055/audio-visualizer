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
    const double freq = config::floorDb;

    std::vector<double> hann = dsp::makeHann(N);
    double hannSum = dsp::sum(hann);
    std::vector<double> samples(N), in(N);


    return 0;
}


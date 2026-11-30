#pragma once
// every header file should have a pragma, pragma once prevents files from being copied during the compilation twice which would cause an error

#include <vector>

// this namespace declares dsp functions 
namespace dsp{

    // Hann window of size N
    std::vector<double> makeHann(int N);

    // sum is a very common function name so keepint it in the dsp namespace prevents collisions
    // Add up every value in a vector
    double sum(const std::vector<double>& v);
    // remember: & is a reference to the original data, so theres no wasting memory on a copy

    // DFT function for now, the FFTW function will replace this soon
    double dftMagnitude(const std::vector<double>& x, int k);
    // params: x is the number of samples, k is the bin

    double toHeight(double amp, double floorDb);
    // from decibal lesson, how strong/loud = how tall the bar should be 



}
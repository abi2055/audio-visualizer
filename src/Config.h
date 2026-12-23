// single place for global variabes across the visualizer 
#pragma once
// Import/link this file once 

// defining a unique namespace
namespace config {
    constexpr int N = 1024;
    constexpr double fs = 48000;
    constexpr double floorDb = -80.0;

    // log band constants
    constexpr int numBars = 30; // the number of bars that would be drawn
    constexpr double fMin = 40.0;
    constexpr double fMax = 20000.0;
}
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>
#include "FFTProcessor.h"

void printSpectrum(const std::vector<double>& magnitudes, double sampleRate) {
    size_t n = magnitudes.size();
    double maxMag = 0;
    for (double m : magnitudes) if (m > maxMag) maxMag = m;

    std::cout << "\n--- Frequency Spectrum ---\n";
    std::cout << std::fixed << std::setprecision(1);

    for (size_t i = 0; i < n; i += n / 16) { // Show 16 bins for brevity
        double freq = (i * sampleRate) / (n * 2);
        double normMag = magnitudes[i] / maxMag;
        int barLength = static_cast<int>(normMag * 50);
        
        std::cout << std::setw(8) << freq << " Hz | " 
                  << std::string(barLength, '#') << "\n";
    }
}

int main() {
    const int numSamples = 1024;
    const double sampleRate = 44100.0;
    const double freq1 = 440.0;  // A4
    const double freq2 = 1200.0; // Higher pitch

    std::cout << "Generating signal: " << freq1 << "Hz and " << freq2 << "Hz sine waves...\n";

    std::vector<double> signal(numSamples);
    for (int i = 0; i < numSamples; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        signal[i] = std::sin(2.0 * M_PI * freq1 * t) + 0.5 * std::sin(2.0 * M_PI * freq2 * t);
    }

    std::cout << "Calculating FFT...\n";
    std::vector<double> magnitudes = FFTProcessor::calculateMagnitude(signal);

    printSpectrum(magnitudes, sampleRate);

    return 0;
}

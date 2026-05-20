#ifndef FFT_PROCESSOR_H
#define FFT_PROCESSOR_H

#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class FFTProcessor {
public:
    using Complex = std::complex<double>;
    using ComplexVector = std::vector<Complex>;

    /**
     * Performs a Fast Fourier Transform (FFT) on the input vector.
     * The size of the input must be a power of two.
     */
    static void fft(ComplexVector& a, bool invert) {
        size_t n = a.size();
        if (n == 1) return;

        ComplexVector a0(n / 2), a1(n / 2);
        for (size_t i = 0; 2 * i < n; i++) {
            a0[i] = a[2 * i];
            a1[i] = a[2 * i + 1];
        }

        fft(a0, invert);
        fft(a1, invert);

        double ang = 2 * M_PI / n * (invert ? -1 : 1);
        Complex w(1), wn(std::cos(ang), std::sin(ang));
        for (size_t i = 0; 2 * i < n; i++) {
            a[i] = a0[i] + w * a1[i];
            a[i + n / 2] = a0[i] - w * a1[i];
            if (invert) {
                a[i] /= 2;
                a[i + n / 2] /= 2;
            }
            w *= wn;
        }
    }

    /**
     * Calculates the magnitude spectrum of a real signal.
     */
    static std::vector<double> calculateMagnitude(const std::vector<double>& signal) {
        size_t n = signal.size();
        ComplexVector complexSignal(n);
        for (size_t i = 0; i < n; ++i) {
            complexSignal[i] = Complex(signal[i], 0.0);
        }

        fft(complexSignal, false);

        std::vector<double> magnitudes(n / 2);
        for (size_t i = 0; i < n / 2; ++i) {
            magnitudes[i] = std::abs(complexSignal[i]);
        }
        return magnitudes;
    }
};

#endif

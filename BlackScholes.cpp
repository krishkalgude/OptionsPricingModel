#include "OptionModels.h"
#include <cmath>
#include <algorithm>
using namespace std;
double custom_erf(double x) {
    const double A1 = 0.254829592, A2 = -0.284496736, A3 = 1.421413741;
    const double A4 = -1.453152027, A5 = 1.061405429, P = 0.3275911;
    int sign = (x >= 0) ? 1 : -1;
    x = fabs(x);
    double t = 1.0 / (1.0 + P * x);
    double y = 1.0 - ((((A5 * t + A4) * t + A3) * t + A2) * t + A1) * t * exp(-x * x);
    return sign * y;
}

double N(double x) {
    return 0.5 * (1.0 + custom_erf(x / sqrt(2.0)));
}

Contract blackScholesOptionPricing(double S0, double K, double r, double sigma, double T, bool isCall) {
    Contract con;
    con.dte = T * 365.2425;

    double d1 = (log(S0 / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
    double d2 = d1 - sigma * sqrt(T);

    if (isCall) {
        con.premium = S0 * N(d1) - K * exp(-r * T) * N(d2);
        con.delta = N(d1);
        con.theta = -(S0 * sigma * N(d1)) / (2 * sqrt(T)) - r * K * exp(-r * T) * N(d2);
        con.rho = K * T * exp(-r * T) * N(d2);
        con.intrinsic_value = max(S0 - K, 0.0);
    } else {
        con.premium = K * exp(-r * T) * N(-d2) - S0 * N(-d1);
        con.delta = N(d1) - 1;
        con.theta = -(S0 * sigma * N(d1)) / (2 * sqrt(T)) + r * K * exp(-r * T) * N(-d2);
        con.rho = -K * T * exp(-r * T) * N(-d2);
        con.intrinsic_value = max(K - S0, 0.0);
    }

    con.gamma = N(d1) / (S0 * sigma * sqrt(T));
    con.vega = S0 * N(d1) * sqrt(T);
    con.implied_volatility = sigma;  

    return con;
}
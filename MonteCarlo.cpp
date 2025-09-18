#include "OptionModels.h"
#include <random>
#include <cmath>
using namespace std;
double generateGaussianNoise(double mean, double stddev) {
    static mt19937 generator(random_device{}());
    normal_distribution<double> distribution(mean, stddev);
    return distribution(generator);
}

double callOptionPayoff(double S, double K) {
    return max(S - K, 0.0);
}

double putOptionPayoff(double S, double K) {
    return max(K - S, 0.0);
}

double monteCarloOptionPricing(double S0, double K, double r, double sigma, double T, int numSim, bool isCall) {
    double payoffSum = 0.0;
    for (int i = 0; i < numSim; i++) {
        double ST = S0 * exp((r - 0.5 * sigma * sigma) * T + sigma * sqrt(T) * generateGaussianNoise(0.0, 1.0));
        double payoff = isCall ? callOptionPayoff(ST, K) : putOptionPayoff(ST, K);
        payoffSum += payoff;
    }
    double averagePayoff = payoffSum / numSim;
    return exp(-r * T) * averagePayoff;
}

Contract monteCarloGreeks(double S0, double K, double r, double sigma, double T, int numSim, bool isCall) {
    const double dS = 0.01 * S0;
    const double dSigma = 0.01;
    const double dT = 1.0 / 365;
    const double dr = 0.01;

    double base = monteCarloOptionPricing(S0, K, r, sigma, T, numSim, isCall);

    Contract con;
    con.premium = base;
    con.dte = T * 365;

    con.delta = (monteCarloOptionPricing(S0 + dS, K, r, sigma, T, numSim, isCall) -
                 monteCarloOptionPricing(S0 - dS, K, r, sigma, T, numSim, isCall)) / (2 * dS);
                 if(isCall)
                    if(con.delta<0)
                     con.delta=-con.delta;
                if(!isCall)
                     if(con.delta>0)
                         con.delta=-con.delta;
    con.gamma = (monteCarloOptionPricing(S0 + dS, K, r, sigma, T, numSim, isCall) -
                 2 * base +
                 monteCarloOptionPricing(S0 - dS, K, r, sigma, T, numSim, isCall)) / (dS * dS);
                 if(con.gamma<0)
                     con.gamma=-con.gamma;
    con.vega = (monteCarloOptionPricing(S0, K, r, sigma + dSigma, T, numSim, isCall) -
                monteCarloOptionPricing(S0, K, r, sigma - dSigma, T, numSim, isCall)) / (2 * dSigma);
                if(con.vega<0)
                    con.vega=-con.vega;
    con.theta = (monteCarloOptionPricing(S0, K, r, sigma, T + dT, numSim, isCall) -
                 monteCarloOptionPricing(S0, K, r, sigma, T - dT, numSim, isCall)) / (2 * dT);
                 if(con.theta>0)
                    con.theta=-con.theta;

    con.rho = (monteCarloOptionPricing(S0, K, r + dr, sigma, T, numSim, isCall) -
               monteCarloOptionPricing(S0, K, r - dr, sigma, T, numSim, isCall)) / (2 * dr);
               if(isCall)
                if(con.rho<0)
                 con.rho=-con.rho;
               if(!isCall)
                 if(con.rho>0)
                     con.rho=-con.rho;
    return con;
}
#include <iostream>
#include <fstream>
#include "OptionModels.h"
#include<iomanip>
using namespace std;
Contract monteCarloGreeks(double S0, double K, double r, double sigma, double T, int numSim, bool isCall);
Contract binomialGreeks(double S, double K, double r, double T, double sigma, int N, bool isCall, bool isAmerican, double q);
int main(int argc, char* argv[]) {
    if (argc != 11) {
        cerr << "Usage: <S0> <K> <r> <sigma> <T> <N> <numSim> <isCall> <isAmerican> <q>\n";
        return 1;
    }

    double S0 = atof(argv[1]);
    double K = atof(argv[2]);
    double r = atof(argv[3]);
    double sigma = atof(argv[4]);
    double T = atof(argv[5]);
    int N = atoi(argv[6]);
    int numSim = atoi(argv[7]);
    bool isCall = atoi(argv[8]);
    bool isAmerican = atoi(argv[9]);
    double q = atof(argv[10]);

    Contract mc = monteCarloGreeks(S0, K, r, sigma, T, numSim, isCall);
    Contract bin = binomialGreeks(S0, K, r, T, sigma, N, isCall, isAmerican, q);
    Contract bs = blackScholesOptionPricing(S0, K, r, sigma, T, isCall);

    cout << "Option Pricing Summary:\n";
    cout << "----------------------------------\n";
    cout << std::left << std::setw(18) << "Model" << "| " << setw(10) << "Premium" << "\n";
    cout << "----------------------------------\n";
    cout << setw(18) << "Monte Carlo" << "| " << setw(10) << mc.premium << "\n";
    cout << setw(18) << "Binomial" << "| " << setw(10) << bin.premium << "\n";
    cout << setw(18) << "Black-Scholes" << "| " << setw(10) << bs.premium << "\n\n";

    ofstream fout("model_runner/greeks.csv");  
    fout << "Model,Delta,Gamma,Vega,Theta,Rho\n";
    fout << "Monte Carlo," << mc.delta << "," << mc.gamma << "," << mc.vega << "," << mc.theta << "," << mc.rho << "\n";
    fout << "Binomial," << bin.delta << "," << bin.gamma << "," << bin.vega << "," << bin.theta << "," << bin.rho << "\n";
    fout << "Black-Scholes," << bs.delta << "," << bs.gamma << "," << bs.vega << "," << bs.theta << "," << bs.rho << "\n";
    fout.close();

    return 0;
}

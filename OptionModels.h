    #ifndef OPTION_MODELS_H
    #define OPTION_MODELS_H

    struct Contract {
        double premium;
        double dte;   
        double delta;
        double gamma;
        double vega;
        double theta;
        double rho;  
        double implied_volatility;  
        double intrinsic_value;     
    };


    Contract blackScholesOptionPricing(double S, double K, double r, double sigma, double T, bool isCall);

    double binomialOptionPricing(double S, double K, double r, double T, double sigma, int N, bool isCall, bool isAmerican, double q);


    double monteCarloOptionPricing(double S0, double K, double r, double sigma, double T, int numSim, bool isCall);


    Contract monteCarloGreeks(double S0, double K, double r, double sigma, double T, int numSim, bool isCall);
    Contract binomialGreeks(double S, double K, double r, double T, double sigma, int N, bool isCall, bool isAmerican, double q);

    #endif

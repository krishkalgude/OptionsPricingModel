import pandas as pd
import matplotlib.pyplot as plt

def plot_greeks():
    df = pd.read_csv('model_runner/greeks.csv')

    greeks = ['Delta', 'Gamma', 'Vega', 'Theta', 'Rho']
    models = df['Model']

    for greek in greeks:
        plt.plot(models, df[greek], marker='o', label=greek)

    plt.title('Greeks Comparison')
    plt.xlabel('Model')
    plt.ylabel('Value')
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig('static/greeks_plot.png')
    plt.close()

if __name__ == '__main__':
    plot_greeks()

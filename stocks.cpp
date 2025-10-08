#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

ifstream f("stocks.in");
ofstream g("stocks.out");

int main() {
    int N, B, L, i, j, k;
    f>>N>>B>>L;

    vector<int> currentValue(N), minValue(N), maxValue(N);
    
    for(i = 0; i < N; i++) f>>currentValue[i]>>minValue[i]>>maxValue[i];

    vector<vector<int>> dp(B + 1, vector<int>(L + 1, -1)); //ne facem o matrice dp cu B linii si L coloane, adica cati dolari avem in total si care ar fi pierderea maxima
    dp[0][0] = 0; //cazul de baza, nu avem niciun stock de cumparat
    int val, profit = 0;
    for(i = 0; i < N; i++) { //verificam fiecare valoare initiala a stock-urilor in parte
        val = currentValue[i];
        
        for(j = B; j >= val; j--)
            for(k = L; k >= val - minValue[i]; k--)
                if(dp[j - val][k - val + minValue[i]] != -1) //scadem din bani: j - val si vedem care ar fi pierderea, adica cand ajunge stock-ul la pretul minim deci: k - (val - minValue[i]) 
                    dp[j][k] = max(dp[j][k], dp[j - val][k - val + minValue[i]] + maxValue[i] - val); //verificam daca avem un maxim precedent, daca nu adaugam pretul maxim cu care putem sa vindem un stock/ o actiune, deci maxValue[i] - val
    }

    for(i = 0; i <= B; i++) //cautam in matrice profitul maxim
        for(j = 0; j <= L; j++)
            if(dp[i][j] != -1) profit = max(dp[i][j], profit);
    
    g<<profit;
}
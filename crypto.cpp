#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

ifstream f("crypto.in");
ofstream g("crypto.out");
#define MOD ((int)1e9 + 7)

int main() {
    int N, L, i, j, pozAlfabet;
    string K, S;
    f>>N>>L>>K>>S;

    vector<char> litere;
    vector exista(25, false); //25 pentru ca sunt 26 de litere in alfabet, dar de la 0 la 25 sunt 26 pozitii
    //bagam intr-un vector prima aparitie a fiecarei litere din subsirul S
    for(char c : S) {
        pozAlfabet = c - 'a'; //ca sa nu fac vectorul de 26+97 pozitii/elemente, facem scaderea in ascii ca sa ocupam mai putin spatiu
        if(exista[pozAlfabet] == false) {
            exista[pozAlfabet] = true;
            litere.push_back(c);
        }
    }

    vector<vector<int>> dp(N + 1, vector(L + 1, 0)); //matricea dp cu N linii si L coloane initializata cu 0, N fiind lungimea cheii si L lungimea subsirului
    dp[0][0] = 1; //in cate moduri putem pune 0 litere din S in 0 caractere din K, 1, adica nu facem nimic, ramane sirul la fel

    for(i = 0; i < N; i++)
        for(j = 0; j <= L; j++) {
            //verificam daca avem o litera sau ?
            if(K[i] == '?')
                for(char c : litere) {
                    dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD; //avem o litera, dar nu stim daca e ce cautam, deci luam suma de deasupra si continuam
                    if(c == S[j]) dp[i+1][j+1] = (dp[i+1][j+1] + dp[i][j]) % MOD; //am gasit litera necesara, deci crestem j-ul, adica cate elemente am gasit din subsir
                }

            if(K[i] != '?') {
                dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD; //acelasi lucru ca deasupra, doar ca nu mai cautam in vectorul cu litere, vedem daca litera din cheie se potriveste
                if(K[i] == S[j]) dp[i+1][j+1] = (dp[i+1][j+1] + dp[i][j]) % MOD;
            }
        }

    g<<dp[N][L]; //elementul din coltul din dreapta jos din matrice e suma finala
} 
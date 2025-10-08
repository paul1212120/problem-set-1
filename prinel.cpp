#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

ifstream f("prinel.in");
ofstream g("prinel.out");

int main() {
    int n, k, i, j, a, x, t_max = 0;
    f>>n>>k;

    vector<int> target(n);
    for(i = 0; i < n; i++) {
        f>>target[i];
        if(target[i] > t_max) t_max = target[i]; //salvam undeva cel mai mare element dintre target-uri ca sa stim pana unde iteram un for
    }
    
    vector<int> p(n);
    for(i = 0; i < n; i++) f>>p[i];
 
    vector<int> nr_op(t_max + 1, 10000000); //aici ne facem un vector pentru cate operatii e nevoie ca sa ajungem la un anumit target, e ca un vector dp
    //punem un numar mare cu care initializam fiecare element, pentru ca n-o sa ajungem niciodata la acel numar de operatii
    nr_op[1] = 0; //caz de baza, numarul e deja 1, deci ne trebuie 0 operatii ca sa ajungem la el

    for(a = 1; a <= t_max; a++) { //trecem prin toate numerele posibile, chiar daca o sa avem nevoie doar de target-urile citite
        if(nr_op[a] > k) continue; //daca un singur element la care incercam sa ajungem deja depaseste k, inseamna ca nu poate fi folosit
    
        for(x = 1; x * x <= a; x++) //verificam toti divizorii
            if(a % x == 0) {
                if(a + x <= t_max) nr_op[a + x] = min(nr_op[a + x], nr_op[a] + 1); //la ambele if-uri verificam divizorii, daca aveam ceva pe pozitia a+x vedem daca e mai mic decat daca am adauga o operatie peste a-ul precedent
                if(a + a / x <= t_max) nr_op[a + a / x] = min(nr_op[a + a / x], nr_op[a] + 1);
            }
    }

    vector<int> dp(k + 1, -1); //ca la knapsack 0-1, facem un vector dp ca sa vedem cel mai mare punctaj pe care il putem face in limita k de operatii, initializam totul cu -1, adica o valoare care nu poate fi atinsa
    dp[0] = 0; //caz de baza, initial avem 0 puncte
    int puncte = 0, op;
    
    for(i = 0; i < n; i++) {
        op = nr_op[target[i]]; //verificam cate operatii folosim pentru un numar de puncte
        
        if(op <= k)
            for(j = k; j >= op; j--)
                if(dp[j - op] != -1) { //vedem daca avem spatiu in vector pentru a lua punctele
                    dp[j] = max(dp[j], dp[j - op] + p[i]);
                    puncte = max(puncte, dp[j]); //verificam daca a fost atins un maxim precedent
                }
    }
    
    g<<puncte;
}
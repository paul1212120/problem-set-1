#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

ifstream f("feribot.in");
ofstream g("feribot.out");

int main() {
    long n, k, i, veh_max = 0, veh_total = 0;
    f>>n>>k;
    
    vector<long> greutate(n); //stocam greutatile fiecarui vehicul
    for(i = 0; i < n; i++) {
        f>>greutate[i];
        veh_total += greutate[i]; //calculam greutatea tuturor vehiculelor la un loc, adica in cel mai rau caz cand k=1 avem toate masinile pe un feribot
        if(greutate[i] > veh_max) veh_max = greutate[i]; //vedem care e greutatea maxima a unui singur vehicul, pentru ca niciun feribot n-o sa aiba o greutate mai mica decat asta
    }
    
    long st = veh_max, dr = veh_total, mid, nr_fer, cost_fer;
    
    while(st < dr) { //facem cautarea binara intre minimul pe care putem sa-l luam, adica greutatea maxima a unei singure masini si greutatea totala
        mid = (dr + st)/2; //ca sa nu trecem prin toate numerele din interval, scadem complexitatea la log n
        nr_fer = 1; cost_fer = 0; //vedem daca ne incadram in k feriboturi
        for(i = 0; i < n; i++) {
            if(mid < cost_fer + greutate[i]) { //daca se ocupa capacitatea/costul unui drum, aducem alt feribot
                nr_fer++;
                cost_fer = 0;
            }
            cost_fer += greutate[i];
        }

        if(nr_fer <= k) dr = mid; //daca ne incadram in k, trebuie sa mai scadem din interval, in caz contrar mai crestem
        else st = mid + 1;
    }
    
    g<<dr; //aici putem sa afisam ori st ori dr pentru ca o sa fie egale la final
}
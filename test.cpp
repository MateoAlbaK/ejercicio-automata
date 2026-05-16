#include <iostream>
#include <string>
#include <fstream>
using namespace std;
int main() {
    ifstream archivo("config_afd.txt");
    string alfabeto; int estado_inicial=-9, num_finales=-9, num_transiciones=-9;
    bool es_final[10] = {false};
    archivo >> alfabeto >> estado_inicial >> num_finales;
    cout << "alf: " << alfabeto << " ini: " << estado_inicial << " numf: " << num_finales << "\n";
    for(int i=0; i<num_finales; i++) { int f=-9; archivo >> f; cout << " f: " << f; es_final[f] = true; }
    archivo >> num_transiciones; cout << "\ntrans: " << num_transiciones << "\n";
    for(int i=0; i<num_transiciones; i++) { int o=-9, d=-9; char s='X'; archivo >> o >> s >> d; cout << "o: " << o << " s: " << s << " d: " << d << "\n"; }
}

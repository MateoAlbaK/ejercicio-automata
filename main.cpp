#include <iostream>
#include <string>
#include <fstream>

using namespace std;

//límites máximos para los estados y el alfabeto
const int MAX_ESTADOS = 10;
const int MAX_ALFABETO = 256;

//Función ir_a usando una matriz 
int ir_a(int estado_actual, char simbolo, int tabla[MAX_ESTADOS][MAX_ALFABETO]) {
    return tabla[estado_actual][(int)simbolo];
}

//toma por parámetros la palabra, alfabeto y transiciones
// Retorna true si la palabra es aceptada, false si es rechazada.
bool evaluarAFD(string palabra, string alfabeto, int tabla[MAX_ESTADOS][MAX_ALFABETO], int estado_inicial, bool es_final[MAX_ESTADOS]) {
    
    int estado_actual = estado_inicial;
    
    for (int i = 0; i < palabra.length(); i++) {
        char simbolo_actual = palabra[i];
        
        if (alfabeto.find(simbolo_actual) == string::npos) {
            return false; 
        }
        
        estado_actual = ir_a(estado_actual, simbolo_actual, tabla);

        if (estado_actual == -1) break;
    }

    if (estado_actual != -1 && es_final[estado_actual]) {
        return true;
    } else {
        return false;
    }
}


//FUNCIONES PARA LEER Y ESCRIBIR CONFIGURACIÓN EN ARCHIVOS


void inicializarTabla(int tabla[MAX_ESTADOS][MAX_ALFABETO]) {
    for(int i = 0; i < MAX_ESTADOS; i++) {
        for(int j = 0; j < MAX_ALFABETO; j++) {
            tabla[i][j] = -1;
        }
    }
}


void escribirConfiguracion(string nombre_archivo, int tabla[MAX_ESTADOS][MAX_ALFABETO], int estado_inicial, bool es_final[MAX_ESTADOS], string alfabeto) {
    ofstream archivo(nombre_archivo);
    
    // Guardar alfabeto
    archivo << alfabeto << endl;
    // Guardar estado inicial
    archivo << estado_inicial << endl;
    
    //Guardar estados finales
    int num_finales = 0;
    for (int i = 0; i < MAX_ESTADOS; i++) if (es_final[i]) num_finales++;
    
    archivo << num_finales << endl; 
    for (int i = 0; i < MAX_ESTADOS; i++) {
        if (es_final[i]) archivo << i << " ";
    }
    archivo << endl;

    //Guardar transiciones
    int num_transiciones = 0;
    for (int i = 0; i < MAX_ESTADOS; i++) {
        for (int j = 0; j < MAX_ALFABETO; j++) {
            if (tabla[i][j] != -1) num_transiciones++;
        }
    }
    
    archivo << num_transiciones << endl; 
    for (int i = 0; i < MAX_ESTADOS; i++) {
        for (int j = 0; j < MAX_ALFABETO; j++) {
            if (tabla[i][j] != -1) {
                archivo << i << " " << (char)j << " " << tabla[i][j] << endl;
            }
        }
    }
    
    archivo.close();
}


bool leerConfiguracion(string nombre_archivo, int tabla[MAX_ESTADOS][MAX_ALFABETO], int &estado_inicial, bool es_final[MAX_ESTADOS], string &alfabeto) {
    ifstream archivo(nombre_archivo);
    if (!archivo.is_open()) return false;

    inicializarTabla(tabla);
    for (int i = 0; i < MAX_ESTADOS; i++) es_final[i] = false;

    archivo >> alfabeto;
    archivo >> estado_inicial;
    
    int num_finales;
    archivo >> num_finales;
    for (int i = 0; i < num_finales; i++) {
        int est_fin;
        archivo >> est_fin;
        es_final[est_fin] = true;
    }

    int num_transiciones;
    archivo >> num_transiciones;
    for (int i = 0; i < num_transiciones; i++) {
        int origen, destino;
        char simbolo;
        archivo >> origen >> simbolo >> destino;
        tabla[origen][(int)simbolo] = destino;
    }

    archivo.close();
    return true;
}

int main() {
    int tabla[MAX_ESTADOS][MAX_ALFABETO];
    int estado_inicial = 0;
    bool es_final[MAX_ESTADOS] = {false};
    string alfabeto;
    
    string archivo_config = "config_afd.txt";

    
    if (!leerConfiguracion(archivo_config, tabla, estado_inicial, es_final, alfabeto)) {
        cout << "--- NO SE ENCONTRO '" << archivo_config << "' ---" << endl;
        cout << "Creando un archivo de configuracion de ejemplo (que acepta la palabra 'ab')..." << endl;
        
       
        inicializarTabla(tabla);
        alfabeto = "ab";
        estado_inicial = 0;
        es_final[2] = true;
        tabla[0]['a'] = 1;
        tabla[1]['b'] = 2;
        
        
        escribirConfiguracion(archivo_config, tabla, estado_inicial, es_final, alfabeto);
        cout << "Archivo creado y configuracion cargada." << endl;
    } else {
        cout << "--- Configuracion cargada exitosamente desde '" << archivo_config << "' ---" << endl;
    }

    
    string cadena;
    cout << "\nIngrese la cadena: ";
    cin >> cadena;

   
    bool aceptada = evaluarAFD(cadena, alfabeto, tabla, estado_inicial, es_final);

    if (aceptada) {
        cout << "Respuesta: Palabra aceptada" << endl;
    } else {
        cout << "Respuesta: Palabra rechazada" << endl;
    }

    return 0;
}
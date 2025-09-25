#include <iostream>
#include <stdlib.h>
#include <vector>
#include <sstream>
#include <string>
#include "BrazoRobotico.h"

using namespace std;

int main(){
	double coorX, coorY, coorZ;
	char h;
	bool holding;
	cout << "Introduce las coordenadas iniciales del robot" << endl;
	cout << "Coordenada X: ";
	cin >> coorX;
	cout << "\nCoordenada Y: ";
	cin >> coorY;
	cout << "\nCoordenada Z: ";
	cin >> coorZ;
	cout << "\nEsta cogiendo? (S/N) ";
	cin >> h;
	if(h == 'S'){
		holding = true;
	}else if(h == 'N'){
		holding = false;
	}else{
		return -1;
	}
        BrazoRobotico br(coorX, coorY, coorZ, holding);
        if(!br.getHold()){
		string cadena;
        	cout << "Coordenadas de pick (separadas por comas): ";
        	cin.ignore();              // descartar el salto de línea que queda en el buffer
        	getline(cin, cadena);      // leer la línea entera

        	stringstream ss(cadena);
        	vector<double> lista_coords;
        	double num;
        	char coma;

        	while (ss >> num) {
            		lista_coords.push_back(num);
            		ss >> coma; // lee la coma si está, si no hay, el stream falla y el bucle acaba
        	}

        // Si hay 3 coordenadas, coger
        	if (lista_coords.size() == 3) {
			br.mover(lista_coords[0], lista_coords[1], lista_coords[2]);
            		br.coger(lista_coords[0], lista_coords[1], lista_coords[2]);
        	} else {
            		cout << "Formato inválido, deben ser 3 números separados por comas.\n";
		}
        }else{
               	cout << "Ya estas cogiendo algo.\n";
       	}
        return 0;
}


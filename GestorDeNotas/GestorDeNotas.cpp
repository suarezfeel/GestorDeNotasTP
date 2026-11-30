/*
* Archivo: GestorDeNotas.cpp
* Autor: Juan Esteban Suarez Cardenas
* Autor 2: Jordan Alejandro Martinez Soto 
* Autor 3: Julian Andres Tunjano Bermudez 
* Fecha: 10/11/2026
* Curso: Técnicas de Programación
* Descripción: Gestor de notas para almacenar y manipular calificaciones.
* Compilar: g++ GestorDeNotas.cpp -o GestorDeNotas
*/
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
using namespace std;
void imprimirArte() {
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⡀⠀⠀⠀⠀⠀⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⡿⠇⠀⠀⠀⠀⢻⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡇⠀⠀⠀⠀⡸⣞⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⠃⠀⠀⠀⢀⣧⢿⣽⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⢴⣿⠆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⠀⠀⣼⣞⡿⣞⡅⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠓⢤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠀⠀⠀⣰⣟⢾⣽⢫⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⢦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣠⢤⣶⡻⣞⣿⣺⢯⣽⣳⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⢠⣄⡀⠀⠀⠀⠀⠙⢦⡀⠀⠀⠀⠀⣀⣠⣤⣿⣽⣻⢾⣽⣷⣾⣽⣻⣞⣷⣳⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠈⢻⣿⣶⣄⡀⠀⠀⠀⣉⣲⣴⢶⣞⡿⣽⣞⡷⣯⢿⡽⣞⣿⠟⠋⠁⠉⠈⠳⣟⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⣿⣿⣿⣿⢶⣾⣿⡽⣯⣟⡾⣽⡷⣯⣟⡽⡾⣽⡯⠁⠀⠀⠀⠀⠀⠀⢮⣭⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⢞⣿⣿⢯⡿⣿⣯⣟⣷⣯⢿⣳⣟⡷⣽⣼⣻⣽⠀⠀⠀⠀⠀⠀⠀⢀⣼⡯⡗⠋⠤⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢾⣿⣿⣯⣽⣾⣿⣾⣗⡿⣯⡷⣯⣟⡷⣞⣼⣿⣀⠀⠀⠀⠀⢀⣠⡿⣏⡗⠈⠐⠈⠅⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣼⠛⠏⠉⠉⠽⢟⢿⣿⣿⣿⣿⣷⣻⢾⡽⣞⡷⠄⡹⣶⢿⣻⢿⣻⡽⢯⣼⢦⠶⠁⠈⠀⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣯⠇⠀⠀⠀⠀⠀⠁⣽⣿⣿⣿⣷⣯⣿⣽⣛⡦⠀⠀⢩⣿⣹⢯⣷⢻⣟⠺⢣⡖⣘⠤⠓⠀⠀⠀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢈⣿⡃⠁⠀⠀⠀⢀⣤⣾⣟⢿⣻⣿⣿⣟⡾⣽⡳⠄⠎⢳⣯⢯⣟⡾⢯⣞⣯⣓⠉⢀⠀⠀⡄⢢⡀⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣷⣷⣶⣳⣶⣺⣿⣿⣳⢯⣟⣿⣿⣳⢯⠛⠅⠃⠀⠀⣴⣿⡿⣬⢶⠾⠙⣊⣥⠾⡒⠊⢁⢠⠣⣌⠀⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢺⡽⣾⡽⣯⣟⣿⡿⣯⣿⣿⣾⢿⣿⠳⢏⣈⢠⠀⠀⣰⢿⡿⣽⣉⡶⠌⠋⠉⣀⡀⠁⠀⠀⠀⣘⡐⣂⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣽⣳⣟⣳⣟⣾⣽⣿⣿⣿⣿⣿⣦⣜⡻⡽⠆⠧⣴⡟⣯⢟⡳⣭⠲⠄⠐⠀⠀⠀⠈⠁⠉⠑⢊⡕⢃⠄⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣿⣾⣿⣯⣿⣾⣿⣿⣿⣿⣿⣿⣿⣿⣾⢧⠀⠹⠾⡵⡞⡽⢢⣃⠐⠀⠀⠄⡐⠀⠀⠀⡘⢦⠘⣌⠀⠀" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠐⠹⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢯⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠒⡈⠀⡀⠄⡑⠢⣉⠴⣈⣆" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢯⣏⡴⣶⣵⣢⢤⢠⡀⡄⢠⠐⡰⢌⡱⠀⡁⡀⠆⡥⠆⡥⣛⡽⣾" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⠔⠉⠀⠀⢽⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣼⣻⢷⣯⡽⣞⣷⣻⡼⣡⢋⡔⠣⠜⡐⢐⠠⡓⣤⣙⣲⣽⣻⢷" << endl;
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⡿⣽⣞⣷⣻⡴⣣⢜⡱⣊⡕⣊⠠⡙⡰⣭⢷⣯⣿⢿" << endl;
}
void limpiarPantalla() {
    for(int i = 5; i > 0; i--) {
    cout << "\n La pantalla se limpiara en " << i << "..." << endl;
    this_thread::sleep_for(chrono::seconds(1));
    }
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

void cargarNotas(vector<vector<float>>& notas, vector<string>& nombres, const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "ERROR: no se pudo abrir " << nombreArchivo << " para leer" << endl;
        return;
    }
    float nota;
    string nombre;
    string linea;
    while (getline(archivo, linea)) {
        // Procesar la línea para extraer nombre y nota
        istringstream iss(linea);
        if (!(iss >> nombre)) {
            continue; // Salta líneas que solo tengan espacios o caracteres \r
        }
        vector<float> notasAlumno;
        while (iss >> nota) {
            notasAlumno.push_back(nota);
        }
        nombres.push_back(nombre);
        notas.push_back(notasAlumno);
    }
    archivo.close();
}
void calcularPromedio(const vector<float>& fila, vector<float>& promedios) {
    if (fila.empty()) {
        cout << "No hay notas para calcular el promedio." << endl;
        promedios.push_back(0.0f); // Agregar un promedio de 0 si no hay notas
        return;
    }
    float suma = 0.0f;
    for (float n : fila) {
        suma += n;
    }
    promedios.push_back(suma / fila.size());
}
// porNombre = true: ordena alfabéticamente (A-Z); false: de mayor a menor promedio
void mezclar(vector<vector<float>>& notas, vector<string>& nombres, vector<float>& promedios, int ini, int mitad, int fin, bool porNombre) {
    vector<vector<float>> auxNotas;
    vector<string> auxNombres;
    vector<float> auxPromedios;

    int i = ini;
    int j = mitad + 1;

    while (i <= mitad && j <= fin) {
        bool tomarIzq;
        if (porNombre) {
            tomarIzq = nombres[i] <= nombres[j];       // alfabético A-Z
        } else {
            tomarIzq = promedios[i] >= promedios[j];   // mayor a menor promedio
        }
        if (tomarIzq) {
            auxNotas.push_back(notas[i]);
            auxNombres.push_back(nombres[i]);
            auxPromedios.push_back(promedios[i]);
            i++;
        } else {
            auxNotas.push_back(notas[j]);
            auxNombres.push_back(nombres[j]);
            auxPromedios.push_back(promedios[j]);
            j++;
        }
    }

    // Copiar sobrantes de la mitad izquierda
    while (i <= mitad) {
        auxNotas.push_back(notas[i]);
        auxNombres.push_back(nombres[i]);
        auxPromedios.push_back(promedios[i]);
        i++;
    }

    // Copiar sobrantes de la mitad derecha
    while (j <= fin) {
        auxNotas.push_back(notas[j]);
        auxNombres.push_back(nombres[j]);
        auxPromedios.push_back(promedios[j]);
        j++;
    }

    // Devolver los tres resultados sincronizados a los vectores originales
    for (size_t k = 0; k < auxNotas.size(); k++) {
        notas[ini + k] = auxNotas[k];
        nombres[ini + k] = auxNombres[k];
        promedios[ini + k] = auxPromedios[k];
    }
}

void mergeSort(vector<vector<float>>& notas, vector<string>& nombres, vector<float>& promedios, int ini, int fin, bool porNombre) {
    if (ini >= fin) return; // Caso base: 0 o 1 estudiante ya está ordenado

    int mitad = (ini + fin) / 2;
    mergeSort(notas, nombres, promedios, ini, mitad, porNombre);
    mergeSort(notas, nombres, promedios, mitad + 1, fin, porNombre);
    mezclar(notas, nombres, promedios, ini, mitad, fin, porNombre);
}

float mayor(const vector<float>& v, int inicio, int final) {
    if (inicio==final) return v[inicio];
    int mitad=(inicio + final )/ 2;
    float izq= mayor(v,inicio,mitad); 
    float dere=mayor(v, mitad + 1,final );
    if (izq > dere) {
        return izq;
    } else {
        return dere;
    }
}

float menor(const vector<float>& v, int inicio, int final) {
    if (inicio==final) return v[inicio];
    int mitad=(inicio + final )/ 2;
    float izq= menor(v,inicio,mitad); 
    float dere=menor(v, mitad + 1,final );
    if (izq < dere) {
        return izq;
    } else {
        return dere;
    }
}

float sumatotal(const vector<float>& v, int inicio, int final) {
    if (inicio== final) return v[inicio];
    int mitad = (inicio +final) / 2; 
    return sumatotal(v,inicio,mitad)+ sumatotal(v,mitad + 1,final);
}

int buscarEstudiante(const vector<string>& nombres, const string& buscado, int ini, int fin) {
    if (ini > fin) {
        return -1;                 
    }
    int mitad = (ini + fin) / 2;
    if (nombres[mitad] == buscado) {
        return mitad;              
    }
    if (buscado < nombres[mitad]) {
        return buscarEstudiante(nombres, buscado, ini, mitad - 1);   
    }
    return buscarEstudiante(nombres, buscado, mitad + 1, fin);      
}

float consultarEstudiante(const vector<float> &promedios, int indiceEstudiante) {
    return promedios[indiceEstudiante];
}
void generarReporte(const vector<string>& nombres, const vector<float>& promedios) {
     const float notaMin = 3.0f; 
     int n=promedios.size(); 
    
       float mayorPromedio = mayor(promedios, 0, n-1 );
       float menorPromedio = menor (promedios, 0, n-1);
       float promedioDePromedios=sumatotal(promedios,0,n-1)/n;
       
       cout<<"\t Reporte del curso \t"<<endl; 

     
    cout << "Promedio mas alto: " << mayorPromedio << " -> ";
    for (int i = 0; i < n; i++) {
        if (promedios[i] == mayorPromedio) cout << nombres[i] << " ";
    }
    cout << endl;

    cout << "Promedio mas bajo: " << menorPromedio << " -> ";
    for (int i = 0; i < n; i++) {
        if (promedios[i] == menorPromedio) cout << nombres[i] << " ";
    }
    cout << endl;

    cout << "Promedio de promedios: " << promedioDePromedios << endl;

    int aprobados = 0, reprobados = 0;
    for (int i = 0; i < n; i++) {
        if (promedios[i] >= notaMin) aprobados++;
        else reprobados++;
    }

    cout << "\nAprobados (" << aprobados << "):" << endl;
    for (int i = 0; i < n; i++) {
        if (promedios[i] >= notaMin) {
            cout << "  - " << nombres[i] << " (" << promedios[i] << ")" << endl;
        }
    }

    cout << "\nReprobados (" << reprobados << "):" << endl;
    for (int i = 0; i < n; i++) {
        if (promedios[i] < notaMin) {
            cout << "  - " << nombres[i] << " (" << promedios[i] << ")" << endl;
            }
        }
    
}
float promedioDePromedios(const vector<float>& v) {
    return sumatotal(v, 0, v.size() - 1) / v.size();
}

 int main () { 
    #ifdef _WIN32
        system("chcp 65001 > nul"); // Consola en UTF-8 para que se vean los caracteres braille
    #endif
    vector<vector<float>> notas;
    vector<string> nombres;
    vector<float> promedios;
    string buscado; 

    cargarNotas(notas,nombres, "notas.txt");

    for (int i=0; i< notas.size(); i++) {
        calcularPromedio(notas[i],promedios);
    }
    int eleccion;
    do {
        imprimirArte();
        cout << "\t Bienvenido al Gestor de Notas\t" << endl;
        cout << "1. Consultar estudiante" << endl; 
        cout << "2. Ranking" << endl; 
        cout << "3. Estadisticas" << endl;
        cout << "4. Agregar estudiante" << endl; 
        cout << "5. Generar reporte"<<endl; 
        cout << "0. Salir" << endl;
        cin >> eleccion; 
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            eleccion = -1; // Cae en default
        }
        if (nombres.empty() && eleccion >= 1 && eleccion <= 3 || eleccion== 5) {
            cout << "No hay datos" << endl;
        }
        else {
            switch (eleccion) {
                case 1: {
                    cout<<"Ingrese el nombre del estudiante a buscar: ";
                    cin >>  buscado;

                    mergeSort(notas, nombres, promedios,0, nombres.size() -1,true); 
                    int posicion= buscarEstudiante(nombres, buscado,0, nombres.size() - 1); 
                    if (posicion != -1) {
                        cout << "El estudiante " << buscado << " se encuentra en la posición " << posicion + 1 << " y tiene un promedio de " << consultarEstudiante(promedios,posicion)<< endl;
                        break;
                    } 
                    else {
                        cout << "El estudiante " << buscado << " no se encuentra en la lista." << endl;
                        break;
                    }
                }
                case 2: {
                    mergeSort(notas, nombres, promedios, 0, nombres.size() - 1,false );
                    for (size_t i = 0; i < nombres.size(); i++) {
                        cout << i + 1 << "  " << nombres[i] << "  " << promedios[i] << endl;
                    }
                    break;
                }
                case 3: {
                    float mayorPromedio = mayor(promedios, 0, promedios.size() - 1);
                    float menorPromedio = menor(promedios, 0, promedios.size() - 1);
                    float PromedioDePromedios = promedioDePromedios(promedios);
                    cout << "Mayor promedio: " << mayorPromedio << endl;
                    cout << "Menor promedio: " << menorPromedio << endl;
                    cout << "Promedio de promedios: " << PromedioDePromedios << endl;
                    break;
                }
                case 4: {
                    string nombreNuevo;
                    cout << "Ingrese el nombre del nuevo estudiante (Una sola palabra): ";
                    cin >> nombreNuevo;
                    
                    int n=nombres.size(); 
                    mergeSort(notas,nombres,promedios,0, n-1, true);
                    if (buscarEstudiante(nombres, nombreNuevo, 0, n-1) !=-1) {
                        cout<<"Ese estudiante ya existe"<<endl; 
                        break; 
                    }

                    vector<float>notasNuevas; 
                    float nota; 
                    cout<<"Ingrese las 4 notas del estudiante (entre 0 y 5)"<<endl; 
                    while (notasNuevas.size()< 4) {
                        cin>>nota; 
                        if (cin.fail()) {
                            cin.clear(); 
                            cin.ignore(10000, '\n');
                            cout<<"Entrada invalida. porfavor,ingrese un numero valido";
                            continue; 
                        }
                        if (nota<0 || nota>5) {
                            cout<<"La nota debe estar entre 0 y 5"<<endl; 
                            continue; 
                        }
                        notasNuevas.push_back(nota); 
                    }
                    ofstream archivo("notas.txt", ios::app);
                    if (!archivo.is_open()) {
                        cerr<<"ERROR: no se pudo abrir notas.txt para escribir"<<endl; 
                        break; 
                    }
                    archivo<<"\n"<<nombreNuevo;
                    for(float n: notasNuevas) {
                        archivo<<" "<<n; 
                    }
                    archivo<<endl; 
                    nombres.push_back(nombreNuevo);
                    notas.push_back(notasNuevas);
                    notas.push_back(notasNuevas);
                    calcularPromedio(notasNuevas,promedios);
                    cout<<"Estudiante Agregado Exitosamente"<<endl; 
                    archivo.close(); 
                    break; 
                }
                case 5: {
                    generarReporte(nombres, promedios);
                    cout << "Reporte generado exitosamente." << endl;
                    break; 
                }
                case 0: {
                    cout << "Saliendo del programa..." << endl;
                    break;
                }
                default: {
                    cout << "Opción inválida. Por favor, intente de nuevo después de la espera." << endl;
                    break;
                }
            }
        }
        limpiarPantalla();
    } 
    while (eleccion != 0); //Esta llave es la del do 
    return 0; 
}
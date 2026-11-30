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
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Códigos de color ANSI
const string RESET   = "\033[0m";
const string ROJO    = "\033[31m";
const string VERDE   = "\033[32m";
const string AMARILLO= "\033[33m";
const string AZUL    = "\033[34m";
const string CIAN    = "\033[36m";
const string NEGRITA = "\033[1m";
/**
 * @brief Imprime en consola el arte en caracteres braille del menú.
 */
void imprimirArte() {
    cout << VERDE << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀" << endl;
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
    cout << "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⡿⣽⣞⣷⣻⡴⣣⢜⡱⣊⡕⣊⠠⡙⡰⣭⢷⣯⣿⢿\n" << RESET << endl;
}
/**
 * @brief Muestra una cuenta regresiva de 5 segundos y limpia la consola.
 *
 * Usa "cls" en Windows y "clear" en los demás sistemas.
 */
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
/**
 * @brief Pausa la ejecución de forma recursiva hasta que el usuario elija continuar,
 * y luego limpia la pantalla.
 */
void esperarParaContinuar() {
    int continuar =0;
    cout << "\nIngrese 1 y presione Enter para continuar: " << endl;
    cin >> continuar;

    if(cin.fail() || continuar != 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << ROJO << "Entrada inválida. Por favor, intente de nuevo." << endl << RESET;
        esperarParaContinuar(); // Llamada recursiva hasta que el usuario ingrese 1
        return;
    }
    cin.ignore(10000, '\n'); // Limpiar el buffer de entrada
    
    if (continuar !=1){
        cout << ROJO << "Entrada inválida. Por favor, intente de nuevo." << endl << RESET;
        esperarParaContinuar(); // Llamada recursiva hasta que el usuario ingrese 1
        return;
    }
    limpiarPantalla();
}

/**
 * @brief Carga los estudiantes y sus notas desde un archivo de texto.
 *
 * Cada línea del archivo tiene el formato: nombre nota1 nota2 nota3 nota4.
 *
 * @param[out] notas Matriz donde se guardan las notas de cada estudiante.
 * @param[out] nombres Vector donde se guardan los nombres.
 * @param[in] nombreArchivo Nombre del archivo a leer (por ejemplo "notas.txt").
 */
void cargarNotas(vector<vector<float>>& notas, vector<string>& nombres, const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << ROJO << "ERROR: no se pudo abrir " << nombreArchivo << " para leer" << endl << RESET;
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
/**
 * @brief Calcula el promedio de las notas de un estudiante y lo agrega al vector.
 *
 * Si la fila está vacía, agrega un promedio de 0.
 *
 * @param[in] fila Notas del estudiante.
 * @param[in,out] promedios Vector de promedios; al final se le agrega el nuevo.
 */
void calcularPromedio(const vector<float>& fila, vector<float>& promedios) {
    if (fila.empty()) {
        cout << ROJO << "No hay notas para calcular el promedio." << endl << RESET;
        promedios.push_back(0.0f); // Agregar un promedio de 0 si no hay notas
        return;
    }
    float suma = 0.0f;
    for (float n : fila) {
        suma += n;
    }
    promedios.push_back(suma / fila.size());
}
/**
 * @brief Mezcla dos mitades ya ordenadas de los vectores (paso de combinar del merge sort).
 *
 * Mueve notas, nombres y promedios al mismo tiempo para que sigan sincronizados.
 *
 * @param[in,out] notas Matriz de notas.
 * @param[in,out] nombres Vector de nombres.
 * @param[in,out] promedios Vector de promedios.
 * @param[in] ini Primera posición de la mitad izquierda.
 * @param[in] mitad Última posición de la mitad izquierda.
 * @param[in] fin Última posición de la mitad derecha.
 * @param[in] porNombre true ordena alfabéticamente (A-Z); false ordena por promedio de mayor a menor.
 */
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
/**
 * @brief Ordena los estudiantes con merge sort (dividir y conquistar).
 *
 * @param[in,out] notas Matriz de notas.
 * @param[in,out] nombres Vector de nombres.
 * @param[in,out] promedios Vector de promedios.
 * @param[in] ini Primera posición del rango a ordenar.
 * @param[in] fin Última posición del rango a ordenar.
 * @param[in] porNombre true ordena por nombre (A-Z); false ordena por promedio (mayor a menor).
 */
void mergeSort(vector<vector<float>>& notas, vector<string>& nombres, vector<float>& promedios, int ini, int fin, bool porNombre) {
    if (ini >= fin) return; // Caso base: 0 o 1 estudiante ya está ordenado

    int mitad = (ini + fin) / 2;
    mergeSort(notas, nombres, promedios, ini, mitad, porNombre);
    mergeSort(notas, nombres, promedios, mitad + 1, fin, porNombre);
    mezclar(notas, nombres, promedios, ini, mitad, fin, porNombre);
}
/**
 * @brief Encuentra el mayor valor de un vector con dividir y conquistar.
 *
 * @param[in] v Vector de valores.
 * @param[in] inicio Primera posición del rango.
 * @param[in] final Última posición del rango.
 * @return El mayor valor dentro del rango.
 */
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
/**
 * @brief Encuentra el menor valor de un vector con dividir y conquistar.
 *
 * @param[in] v Vector de valores.
 * @param[in] inicio Primera posición del rango.
 * @param[in] final Última posición del rango.
 * @return El menor valor dentro del rango.
 */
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
/**
 * @brief Suma los valores de un vector con dividir y conquistar.
 *
 * @param[in] v Vector de valores.
 * @param[in] inicio Primera posición del rango.
 * @param[in] final Última posición del rango.
 * @return La suma de los valores dentro del rango.
 */
float sumatotal(const vector<float>& v, int inicio, int final) {
    if (inicio== final) return v[inicio];
    int mitad = (inicio +final) / 2; 
    return sumatotal(v,inicio,mitad)+ sumatotal(v,mitad + 1,final);
}
/**
 * @brief Busca un estudiante por nombre con búsqueda binaria recursiva.
 *
 * Los nombres deben estar ordenados alfabéticamente (A-Z).
 *
 * @param[in] nombres Vector de nombres ordenado.
 * @param[in] buscado Nombre del estudiante a buscar.
 * @param[in] ini Primera posición del rango de búsqueda.
 * @param[in] fin Última posición del rango de búsqueda.
 * @return La posición del estudiante, o -1 si no está en la lista.
 */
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
/**
 * @brief Obtiene el promedio de un estudiante.
 *
 * @param[in] promedios Vector de promedios.
 * @param[in] indiceEstudiante Posición del estudiante en el vector.
 * @return El promedio del estudiante.
 */
float consultarEstudiante(const vector<float> &promedios, int indiceEstudiante) {
    return promedios[indiceEstudiante];
}
/**
 * @brief Imprime el reporte del curso.
 *
 * Muestra el promedio más alto y el más bajo con sus estudiantes, el promedio
 * de promedios, y las listas de aprobados y reprobados (nota mínima 3.0).
 *
 * @param[in] nombres Vector de nombres.
 * @param[in] promedios Vector de promedios (no debe estar vacío).
 */
void generarReporte(const vector<vector<float>>& notas, const vector<string>& nombres, const vector<float>& promedios) {
     const float notaMin = 3.0f; 
     int n=promedios.size(); 

        vector<vector<float>> notasOrdenadas = notas;
        vector<string> nombresOrdenados = nombres;
        vector<float> promediosOrdenados = promedios;
        mergeSort(notasOrdenadas, nombresOrdenados, promediosOrdenados, 0, n - 1, false);

       float mayorPromedio = mayor(promedios, 0, n-1 );
       float menorPromedio = menor (promedios, 0, n-1);
       float promedioDePromedios=sumatotal(promedios,0,n-1)/n;
       
       cout<<"\t Reporte del curso \t"<<endl; 

     
    cout << AMARILLO << "Promedio mas alto: " << mayorPromedio << " -> " << RESET;
    for (int i = 0; i < n; i++) {
        if (promedios[i] == mayorPromedio) cout << nombres[i] << " ";
    }
    cout << endl;

    cout << ROJO<< "Promedio mas bajo: " << menorPromedio << " -> " << RESET;
    for (int i = 0; i < n; i++) {
        if (promediosOrdenados[i] == menorPromedio) cout << nombres[i] << " ";
    }
    cout << endl;

    cout << "Promedio de promedios: " << promedioDePromedios << endl;

    int aprobados = 0, reprobados = 0;
    for (int i = 0; i < n; i++) {
        if (promediosOrdenados[i] >= notaMin) aprobados++;
        else reprobados++;
    }

    cout << VERDE << "\nAprobados (" << aprobados << "):" << endl << RESET;
    for (int i = 0; i < n; i++) {
        if (promediosOrdenados[i] >= notaMin) {
            cout << "  - " << nombresOrdenados[i] << " (" << promediosOrdenados[i] << ")" << endl;
        }
    }

    cout << ROJO << "\nReprobados (" << reprobados << "):" << endl << RESET;
    for (int i = 0; i < n; i++) {
        if (promedios[i] < notaMin) {
            cout << "  - " << nombres[i] << " (" << promedios[i] << ")" << endl;
            }
        }
    
}
/**
 * @brief Calcula el promedio de todos los valores de un vector.
 *
 * @param[in] v Vector de promedios (no debe estar vacío).
 * @return El promedio de los valores.
 */
float promedioDePromedios(const vector<float>& v) {
    return sumatotal(v, 0, v.size() - 1) / v.size();
}
/**
 * @brief Programa principal: carga las notas y muestra el menú del gestor.
 *
 * @return 0 si el programa termina correctamente.
 */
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
        if (nombres.empty() && (eleccion >= 1 && eleccion <= 3 || eleccion== 5) ) {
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
                    if(n>0){
                        mergeSort(notas, nombres, promedios, 0, n - 1,true);
                        if(buscarEstudiante(nombres, nombreNuevo, 0, n - 1) != -1) {
                            cout << ROJO << "El estudiante " << nombreNuevo << " ya existe en la lista." << endl << RESET;
                            break; 
                        }
                    }
                    
                    vector<float>notasNuevas; 
                    float nota; 
                    cout<<"Ingrese las 4 notas del estudiante (entre 0 y 5)"<<endl; 
                    while (notasNuevas.size()< 4) {
                        cin>>nota; 
                        if (cin.fail()) {
                            cin.clear(); 
                            cin.ignore(10000, '\n');
                            cout<<"Entrada invalida. porfavor,ingrese un numero valido" << ROJO<< " ( si digito una coma ',' y despues de ella digito otro numero, el numero sera redondeado)"<< RESET<< endl; 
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
                        cerr<< ROJO << "ERROR: no se pudo abrir notas.txt para escribir"<<endl << RESET; 
                        break; 
                    }
                    archivo<<"\n"<<nombreNuevo;
                    for(float n: notasNuevas) {
                        archivo<<" "<<n; 
                    }
                    archivo<<endl; 
                    nombres.push_back(nombreNuevo);
                    notas.push_back(notasNuevas);
                    calcularPromedio(notasNuevas,promedios);
                    cout<< VERDE << "Estudiante Agregado Exitosamente"<<endl << RESET; 
                    archivo.close(); 
                    break; 
                }
                case 5: {
                    generarReporte(notas, nombres, promedios);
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
        if (eleccion != 0) {
            esperarParaContinuar();
        }
    } 
    while (eleccion != 0); //Esta llave es la del do 
    return 0; 
}
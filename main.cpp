#include <iostream>
#include <vector>
#include <random>
#include <chrono>

//Sorts (Esto si lo hice yo inge

//Insertion Sort ---
void insertionSort(std::vector<int>& arr) {
    for (int i=1; i<arr.size(); i++) {
        int valorActual = arr[i];
        int posfinal = i;
        while (posfinal>0 && valorActual<arr[posfinal-1]) {
            arr[posfinal] = arr[posfinal-1];
            posfinal--;
        }
        arr[posfinal] = valorActual;
    }
}

// --- Selection Sort ---
void selectionSort(std::vector<int>& arr) {
    for (int i=0; i<arr.size(); i++) {
        int posmenor = i;
        for (int j=i + 1; j<arr.size(); j++) {
            if (arr[j]<arr[posmenor])
                posmenor = j;
        }
        int numeroA = arr[i];
        arr[i] = arr[posmenor];
        arr[posmenor] = numeroA;
    }
}

// --- Bubble Sort ---
void bubbleSort(std::vector<int>& arr) {
    bool ordenado = false;
    while (ordenado==false) {
        ordenado = true;
        for (int i=0; i<arr.size()-1; i++) {
            if (arr[i] > arr[i+1]) {
                int numeroA = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = numeroA;
                ordenado = false;
            }
        }
    }
}

//Merge Sort
void mezclar(std::vector<int>& arr, int inicio, int medio, int fin) {
    int mitad1 = medio-inicio+1;
    int mitad2 = fin-medio;

    std::vector<int> izquierda(mitad1);
    std::vector<int> derecha(mitad2);
    for(int i=0; i<mitad1; i++){
        izquierda[i] = arr[inicio+i];
    }
    for(int j=0; j<mitad2; j++){
        derecha[j] = arr[medio+1+j];
    }

    int i=0;
    int j=0;
    int k=inicio;

    while(i<mitad1 && j<mitad2) {
        if(izquierda[i]<=derecha[j]) {
            arr[k] = izquierda[i];
            i++;
        } else {
            arr[k] = derecha[j];
            j++;
        }
        k++;
    }
    while(i<mitad1) {
        arr[k] = izquierda[i];
        i++;
        k++;
    }
    while(j<mitad2) {
        arr[k] = derecha[j];
        j++;
        k++;
    }
}

void mergeSort(std::vector<int>& arr, int inicio, int fin) {
    if(inicio>=fin)
        return;
    int medio = inicio+(fin-inicio)/2;
    mergeSort(arr, inicio, medio);
    mergeSort(arr, medio+1, fin);
    mezclar(arr, inicio, medio, fin);
}

//Quick Sort
int particion(std::vector<int>& arr, int inicio, int fin) {
    int pivote = arr[fin];
    int posmenor = inicio-1;

    for(int j=inicio; j<fin; j++) {
        if(arr[j]<pivote) {
            posmenor++;
            int numeroA = arr[posmenor];
            arr[posmenor] = arr[j];
            arr[j] = numeroA;
        }
    }
    int numeroA = arr[posmenor+1];
    arr[posmenor+1] = arr[fin];
    arr[fin] = numeroA;

    return posmenor+1;
}

void quickSort(std::vector<int>& arr, int inicio, int fin) {
    if(inicio<fin) {
        int posPivote = particion(arr, inicio, fin);
        quickSort(arr, inicio, posPivote-1);
        quickSort(arr, posPivote+1, fin);
    }
}

//Heap Sort
void armarHeap(std::vector<int>& arr, int tamano, int i) {
    int posmayor = i;
    int hijoIzq = 2*i+1;
    int hijoDer = 2*i+2;

    if(hijoIzq<tamano && arr[hijoIzq]>arr[posmayor]){
        posmayor = hijoIzq;
    }
    if(hijoDer<tamano && arr[hijoDer]>arr[posmayor]){
        posmayor = hijoDer;
    }
    if(posmayor!=i) {
        int numeroA = arr[i];
        arr[i] = arr[posmayor];
        arr[posmayor] = numeroA;
        armarHeap(arr, tamano, posmayor);
    }
}

void heapSort(std::vector<int>& arr) {
    int tamano = arr.size();

    for(int i=tamano/2-1; i>=0; i--) {
        armarHeap(arr, tamano, i);
    }
    for(int i=tamano-1; i>0; i--) {
        int numeroA = arr[0];
        arr[0] = arr[i];
        arr[i] = numeroA;
        armarHeap(arr, i, 0);
    }
}

//Esto lo hizo la ia pero mas que nada es un generador de arreglos con una cantidad n de numeros aleatorios
std::vector<int> generarArregloAleatorio(int tamano) {
    std::vector<int> arreglo(tamano);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distribucion(1, 100000);

    for(int i = 0; i < tamano; i++) {
        arreglo[i] = distribucion(gen);
    }
    return arreglo;
}


int main() {
    std::vector<int> tamanos = {1000, 100000};

    for(int tamano : tamanos) {
        std::vector<int> arregloBase = generarArregloAleatorio(tamano);

        std::vector<int> copiaInsertion = arregloBase;
        std::vector<int> copiaSelection = arregloBase;
        std::vector<int> copiaBubble = arregloBase;
        std::vector<int> copiaMerge = arregloBase;
        std::vector<int> copiaQuick = arregloBase;
        std::vector<int> copiaHeap = arregloBase;

        auto inicio = std::chrono::high_resolution_clock::now();
        insertionSort(copiaInsertion);
        auto fin = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duracion = fin - inicio;
        std::cout << "Insertion Sort, " << tamano << ", " << duracion.count() << "\n";

        inicio = std::chrono::high_resolution_clock::now();
        selectionSort(copiaSelection);
        fin = std::chrono::high_resolution_clock::now();
        duracion = fin - inicio;
        std::cout << "Selection Sort, " << tamano << ", " << duracion.count() << "\n";

        inicio = std::chrono::high_resolution_clock::now();
        bubbleSort(copiaBubble);
        fin = std::chrono::high_resolution_clock::now();
        duracion = fin - inicio;
        std::cout << "Bubble Sort, " << tamano << ", " << duracion.count() << "\n";

        inicio = std::chrono::high_resolution_clock::now();
        mergeSort(copiaMerge, 0, copiaMerge.size() - 1);
        fin = std::chrono::high_resolution_clock::now();
        duracion = fin - inicio;
        std::cout << "Merge Sort, " << tamano << ", " << duracion.count() << "\n";

        inicio = std::chrono::high_resolution_clock::now();
        quickSort(copiaQuick, 0, copiaQuick.size() - 1);
        fin = std::chrono::high_resolution_clock::now();
        duracion = fin - inicio;
        std::cout << "Quick Sort, " << tamano << ", " << duracion.count() << "\n";

        inicio = std::chrono::high_resolution_clock::now();
        heapSort(copiaHeap);
        fin = std::chrono::high_resolution_clock::now();
        duracion = fin - inicio;
        std::cout << "Heap Sort, " << tamano << ", " << duracion.count() << "\n";
    }

    return 0;
}

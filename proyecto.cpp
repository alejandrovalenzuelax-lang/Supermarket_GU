//
// Created by Howard Alejandro Elguera Valenzuela on 22/04/26.
//
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int OpcionMenu = 1;
    string nombresArchivosInventario[2]= {
        "inventario_16_04_2026.txt",  //lunes
        "inventario_19_04_2026.txt" //miercoles
    };
    int indiceInventario = 0;
    string nombresArchivos[7] = {
    "ventas_16_04_2026.txt",  //lunes
    "ventas_17_04_2026.txt", //martes
    "ventas_18_04_2026.txt", //miercoles
    "ventas_19_04_2026.txt", //jueves
    "ventas_20_04_2026.txt",  //viernes
    "ventas_21_04_2026.txt", //sabado
    "ventas_22_04_2026.txt" //domingo
};
    string Cajeros[5] = {"Alex", "Rose", "Dayana", "Paola", "Alexis"};
    string nombresProductos[20] = {
        "Leche", "Pan", "Queso", "Mantequilla", "Huevos",
        "Jamón", "Yogurt", "Cerveza", "Refresco", "Jugo",
        "Aceite", "Sal", "Azúcar", "Harina", "Arroz",
        "Pasta", "Tomate", "Papas", "Cebolla", "Manzana"
    };
    string TipoDePago[2] = {"Efectivo", "Tarjeta"};
    int MetodoPago;
    float datosProductos[20][3] = {
        {1, 50, 2.50},      // Leche
        {2, 40, 1.80},      // Pan
        {3, 25, 5.00},      // Queso
        {4, 30, 3.50},      // Mantequilla
        {5, 60, 2.20},      // Huevos
        {6, 20, 8.00},      // Jamón
        {7, 45, 2.80},      // Yogurt
        {8, 35, 4.50},      // Cerveza
        {9, 100, 1.50},     // Refresco
        {10, 55, 2.00},     // Jugo
        {11, 28, 6.00},     // Aceite
        {12, 80, 0.80},     // Sal
        {13, 50, 1.20},     // Azúcar
        {14, 40, 1.50},     // Harina
        {15, 60, 2.00},     // Arroz
        {16, 50, 1.30},     // Pasta
        {17, 35, 0.90},     // Tomate
        {18, 70, 1.10},     // Papas
        {19, 65, 0.75},     // Cebolla
        {20, 55, 1.50}      // Manzana
    };
    int IdProducto;
    int OpcionProducto=1;
    float CantidadProducto;
    int ContadorVentas = 0;
    string NombreProducto;
    int Cajero;
    int OpcionBusqueda=1;

    while (OpcionMenu != 0) {
        cout << "======================= MENU ====================" << endl;
        cout << " 1.-        Realizar Simulacion" << endl;
        cout << " 2.-        Generar Ventas" << endl;
        cout << " 3.-        Busqueda Administrativa" << endl;
        cout << " Selecciona 0 para salir" << endl;
        cout << " Escoge una opcion: ";
        cin >> OpcionMenu;

        switch (OpcionMenu) {
            case 1: {
                cout << "============ Iniciando simulacion =============" << endl;
                for (int i=0; i<=6; i++){
                    cout << "Simulacion del dia " << i+1 << endl;
                    if (i == 1 || i == 3) {
                        cout << "Dia de inventario, reponiendo productos..." << endl;
                        ofstream archivoInventario(nombresArchivosInventario[indiceInventario], ios::app);
                        for (int j = 0; j < 20; j++) {
                            if (datosProductos[j][1] < 20) {
                                datosProductos[j][1] += 50;
                            }
                            
                            archivoInventario << datosProductos[j][0] << "," << nombresProductos[j] << "," << datosProductos[j][1] << "," << datosProductos[j][2] << endl;
                        }
                        indiceInventario++;
                        archivoInventario.close();
                        cout << "Inventario repuesto." << endl;
                    }
                    
                    for (int j = 0; j < 20; j++) {
                        int IdProductoSimulado = rand() % 20 + 1;
                        int CantidadSimulada = rand() % 5 + 1;
                        int MetodoPagoSimulado = rand() % 2 + 1;
                        int CajeroSimulado = rand() % 5 + 1;
                        int TotalVentaSimulado = CantidadSimulada * datosProductos[IdProductoSimulado-1][2];
                        
                        if (CantidadSimulada <= datosProductos[j][1]) {
                            datosProductos[j][1] -= CantidadSimulada;
                            ContadorVentas++;
                            ofstream archivoVentas(nombresArchivos[i], ios::app);
                            archivoVentas << ContadorVentas << "," << Cajeros[CajeroSimulado-1] << "," << IdProductoSimulado << "," << nombresProductos[j] << "," << CantidadSimulada << "," << TotalVentaSimulado << "," << TipoDePago[MetodoPagoSimulado-1] << endl;
                            archivoVentas.close();
                        }
                        
                    }
                    cout << "Simulación del día " << i+1 << " completada." << endl;
                }
                break;
            }
                
            case 2: {
                cout << "============ Generar Ventas =============" << endl;
                cout << "Selecciona el cajero que atenderá la venta: " << endl;
                cout << "Cajeros disponibles: " << endl;
                for (int i = 0; i < 5; i++) {
                    cout << i+1 << ".- " << Cajeros[i] << endl;
                }
                cin >> Cajero;
                while(OpcionProducto!=0){
                cout << "\n--- CATÁLOGO DE PRODUCTOS ---" << endl;
                for (int i = 0; i<20 ; i++){
                    cout <<i+1 << ".- " << nombresProductos[i] << " ";
                    cout << endl;
                }
                cout << "Selecciona el ID del producto que deseas comprar (0 para salir): ";
                cin >> IdProducto;
                if (IdProducto == 0) {
                    break;
                }
                cout << "Ingresa la cantidad que deseas comprar: ";
                cin >> CantidadProducto;
                cout << "Selecciona el método de pago: " << endl;
                for (int i = 0; i < 2; i++) {
                    cout << i+1 << ".- " << TipoDePago[i] << endl;
                }
                cin >> MetodoPago;

                for (int i = 0; i<20 ; i++){
                    if (IdProducto == datosProductos[i][0]){
                        if (CantidadProducto <= datosProductos[i][1])
                        {
                            datosProductos[i][1] -= CantidadProducto;
                            float TotalVenta = CantidadProducto * datosProductos[i][2];
                            ContadorVentas++;

                            ofstream archivoVentas("ventas_23_04_2026.txt", ios::app);
                            archivoVentas << ContadorVentas << "," << Cajeros[Cajero-1] << "," << IdProducto << "," << nombresProductos[i] << "," << CantidadProducto << "," << TotalVenta << "," << TipoDePago[MetodoPago-1] << endl;
                            archivoVentas.close();
                        }
                    }
                }
            }   
                break;
            }
                
            case 3: {
                while (OpcionBusqueda != 0) {
                cout << "=============== BUSQUEDA ADMINISTRATIVA ===============" << endl;
                cout << "Selecciona la opción de búsqueda:" << endl;
                cout << "1. Buscar cuantas veces se ha vendido un producto" << endl;
                cout << "2. Buscar cuantas ventas con tarjeta o efectivo" << endl;
                cout << "3. Buscar cuantas ventas tiene un cajero" << endl;
                cout << "Escoge una opción (0 para salir): ";
                cin >> OpcionBusqueda;
                switch (OpcionBusqueda) {
                    case 1: {
                        for (int i = 0; i < 20; i++) {
                            cout << i+1 << ".- " << nombresProductos[i] << endl;
                        }
                        
                        int IdBusquedaInt;
                        int ContadorProducto = 0;
                        cout << "Ingresa el ID del producto a buscar: ";
                        cin >> IdBusquedaInt;

                        string IdBusqueda = to_string(IdBusquedaInt);

                        ifstream archivoVentas("ventas_23_04_2026.txt");

                        if (!archivoVentas.is_open()) {
                            cout << "No se pudo abrir el archivo de ventas." << endl;
                            break;
                        }

                        string linea;
                        while (getline(archivoVentas, linea)) {
                            if (linea.find(IdBusqueda) != string::npos) {
                                ContadorProducto++;
                                cout << "Venta encontrada: " << linea << endl;
                            }
                        }
                        archivoVentas.close();
                        cout << "El producto " << nombresProductos[IdBusquedaInt-1] << " con ID " << IdBusqueda << " se ha vendido " << ContadorProducto << " veces." << endl;
                        break;
                    }
                    case 2: {
                        for (int i = 0; i < 2; i++) {
                            cout << i+1 << ".- " << TipoDePago[i] << endl;
                        }
                        string MetodoBusqueda;
                        cout << "Ingresa el método de pago a buscar: Tarjeta o Efectivo: ";
                        cin >> MetodoBusqueda;

                        ifstream archivoVentas("ventas_23_04_2026.txt");

                        if (!archivoVentas.is_open()) {
                            cout << "No se pudo abrir el archivo de ventas." << endl;
                            break;
                        }

                        string linea;
                        int ContadorMetodo = 0;

                        while (getline(archivoVentas, linea)) {
                            if (linea.find(MetodoBusqueda) != string::npos) {
                                ContadorMetodo++;
                                cout << "Venta encontrada: " << linea << endl;
                            }
                        }
                        archivoVentas.close();

                        cout << "El método de pago " << MetodoBusqueda << " se ha utilizado en " << ContadorMetodo << " ventas." << endl;
                        break;
                    }
                    case 3: {
                        for (int i = 0; i < 5; i++) {
                            cout << i+1 << ".- " << Cajeros[i] << endl;
                        }
                        string CajeroBusqueda;
                        cout << "Ingresa el nombre del cajero a buscar: ";
                        cin >> CajeroBusqueda;
                        ifstream archivoVentas("ventas_23_04_2026.txt");
                        if (!archivoVentas.is_open()) {
                            cout << "No se pudo abrir el archivo de ventas." << endl;
                            break;
                        }
                        string linea;
                        int ContadorCajero = 0;
                        while (getline(archivoVentas, linea)) {
                            if (linea.find(CajeroBusqueda) != string::npos) {
                                ContadorCajero++;
                                cout << "Venta encontrada: " << linea << endl;
                            }
                        }
                        archivoVentas.close();
                        cout << CajeroBusqueda << " ha realizado " << ContadorCajero << " ventas." << endl;
                        break;
                    }
                    default: {
                        cout << "Opción no válida" << endl;
                        break;
                    }
                }
            }
            break;
        }
            default: {
                cout << "Opción no válida" << endl;
                break;
            }
    }
    }
    cout << " Programa finalizado" << endl;
    return 0;
}
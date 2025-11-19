//Protecto_CrisJimenez
#include <iostream>
#include <string>
#include <ctime>    
#include <cstdlib> 
#include <iomanip>  
#include <cstdio>
#include <windows.h>   // >>>>>>>>>> Para gotoxy <<<<<<<<<<
#include <algorithm>

using namespace std;

const int MAX = 10;

// VECTORES (tamaño 10)
int numeroPago[MAX];           
string fecha[MAX];             
string hora[MAX];              
string cedula[MAX];
string nombre[MAX];
string apellido1[MAX];
string apellido2[MAX];
int numeroCaja[MAX];           
int tipoServicio[MAX];        
string numeroFactura[MAX];
double montoPagar[MAX];
double montoComision[MAX];
double montoDeducido[MAX];
double montoPagaCliente[MAX];
double vuelto[MAX];

int contador = 0;              
int siguienteNumeroPago = 1;   

// ---------------------------
//   FUNCION GOTXY
// ---------------------------
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


string aMayusculas(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(), ::toupper);
    return texto;
}


void inicializarVectores();
void mostrarMenuPrincipal();
void realizarPagos();
void consultarPagos();
void modificarPagos();
void eliminarPagos();
void submenuReportes();
int buscarIndicePorNumeroPago(int num);
void verTodosLosPagos();
void verPagosPorTipoServicio();
void verPagosPorCodigoCaja();
void verDineroComisionadoPorServicios();
void mostrarPagoEnIndice(int idx);
void pausarPantalla();
double calcularComision(int tipo, double monto);
void recalcularMontos(int idx);
void obtenerFechaHoraActual(string &f, string &h);


int main() {
    srand((unsigned) time(NULL));
    inicializarVectores();

    int opcion;
    do {
        mostrarMenuPrincipal();
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1: inicializarVectores(); break;
            case 2: realizarPagos(); break;
            case 3: consultarPagos(); break;
            case 4: modificarPagos(); break;
            case 5: eliminarPagos(); break;
            case 6: submenuReportes(); break;
            case 7: cout << "\nSaliendo del programa. Hasta luego.\n"; break;
            default: cout << "Opcion invalida. Intente otra vez.\n"; break;
        }
    } while (opcion != 7);

    return 0;
}


void inicializarVectores() {
    for (int i = 0; i < MAX; i++) {
        numeroPago[i] = 0;
        fecha[i] = "";
        hora[i] = "";
        cedula[i] = "";
        nombre[i] = "";
        apellido1[i] = "";
        apellido2[i] = "";
        numeroCaja[i] = 0;
        tipoServicio[i] = 0;
        numeroFactura[i] = "";
        montoPagar[i] = 0.0;
        montoComision[i] = 0.0;
        montoDeducido[i] = 0.0;
        montoPagaCliente[i] = 0.0;
        vuelto[i] = 0.0;
    }
    contador = 0;
    siguienteNumeroPago = 1;
    cout << "\nVectores inicializados correctamente.\n";
    pausarPantalla();
}

// ---------------------------------------------------
void mostrarMenuPrincipal() {
    cout << "\n========================================\n";
    cout << " UNIVERSIDAD TECNOLOGICA COSTARRICENSE\n";
    cout << " INGENIERIA EN SISTEMAS COMPUTACIONALES\n";
    cout << " PROGRAMACION I - ING. Benjamin Curling\n";
    cout << "========================================\n";
    cout << "Menu Principal\n";
    cout << "1. Inicializar Vectores\n";
    cout << "2. Realizar Pagos\n";
    cout << "3. Consultar Pagos\n";
    cout << "4. Modificar Pagos\n";
    cout << "5. Eliminar Pagos\n";
    cout << "6. Submenu Reportes\n";
    cout << "7. Salir\n";
    cout << "----------------------------------------\n";
    cout << "Registros actuales: " << contador << " / " << MAX << "\n";
}


void realizarPagos() {
    if (contador >= MAX) {
        cout << "\nVectores Llenos. No se pueden ingresar mas pagos.\n";
        pausarPantalla();
        return;
    }

    char opcion = 'S';
    while ((opcion == 'S' || opcion == 's') && contador < MAX) {

        system("cls");
        int idx = contador;

        numeroPago[idx] = siguienteNumeroPago;
        siguienteNumeroPago++;

        obtenerFechaHoraActual(fecha[idx], hora[idx]);

       
        gotoxy(5, 2);  cout << "--- Registro de Pago (posicion " << idx + 1 << ") ---";

        gotoxy(5, 5);  cout << "Cedula:";
        gotoxy(5, 7);  cout << "Nombre:";
        gotoxy(40, 7); cout << "Apellido1:";
        gotoxy(70, 7); cout << "Apellido2:";

        gotoxy(5, 10); cout << "Tipo servicio (1=Luz,2=Tel,3=Agua):";
        gotoxy(5, 12); cout << "Numero factura:";
        gotoxy(55, 12); cout << "Monto a pagar:";
        gotoxy(5, 14); cout << "Monto que paga el cliente:";

      

        gotoxy(15, 5);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, cedula[idx]);

        gotoxy(15, 7);
        getline(cin, nombre[idx]);
        nombre[idx] = aMayusculas(nombre[idx]);

        gotoxy(51, 7);
        getline(cin, apellido1[idx]);
        apellido1[idx] = aMayusculas(apellido1[idx]);

        gotoxy(90, 7);
        getline(cin, apellido2[idx]);
        apellido2[idx] = aMayusculas(apellido2[idx]);

        numeroCaja[idx] = (rand() % 3) + 1;

        gotoxy(45, 10);
        cin >> tipoServicio[idx];
        cin.ignore();

        gotoxy(30, 12);
        getline(cin, numeroFactura[idx]);

        gotoxy(75, 12);
        cin >> montoPagar[idx];
        cin.ignore();

        montoComision[idx] = calcularComision(tipoServicio[idx], montoPagar[idx]);
        montoDeducido[idx] = montoPagar[idx] - montoComision[idx];

        gotoxy(33, 14);
        cin >> montoPagaCliente[idx];
        cin.ignore();

        vuelto[idx] = montoPagaCliente[idx] - montoPagar[idx];

        
        gotoxy(5, 17); cout << "Pago registrado correctamente.";
        gotoxy(5, 18); cout << "Numero Pago: " << numeroPago[idx];
        gotoxy(5, 19); cout << "Comision generada: " << montoComision[idx];
        gotoxy(5, 20); cout << "Vuelto: " << vuelto[idx];

        contador++;

        gotoxy(5, 23);
        cout << "Desea ingresar otro pago? (S/N): ";
        cin >> opcion;
        cin.ignore();
    }

    pausarPantalla();
}


// ---------------------------------------------------
void consultarPagos() {
    system("cls");
    gotoxy(5,2); cout << "=== CONSULTAR PAGOS ===";

    if (contador == 0) {
        gotoxy(5,4); cout << "No hay pagos registrados.";
        pausarPantalla();
        return;
    }

    int num;
    gotoxy(5,4); cout << "Ingrese el numero de pago a consultar: ";
    cin >> num;
    cin.ignore();

    int idx = buscarIndicePorNumeroPago(num);
    if (idx == -1) {
        gotoxy(5,6); cout << "Pago no se encuentra Registrado.";
    } else {
        gotoxy(5,6); cout << "Pago encontrado:";
        mostrarPagoEnIndice(idx);   
    }

    pausarPantalla();
}


// ---------------------------------------------------
void modificarPagos() {
    if (contador == 0) {
        cout << "\nNo hay pagos registrados.\n";
        pausarPantalla();
        return;
    }

    int num;
    cout << "\nIngrese el numero de pago a modificar: ";
    cin >> num;
    cin.ignore();

    int idx = buscarIndicePorNumeroPago(num);
    if (idx == -1) {
        cout << "Pago no se encuentra Registrado.\n";
        pausarPantalla();
        return;
    }

    cout << "\nDatos actuales del pago:\n";
    mostrarPagoEnIndice(idx);

    int opcion;
    do {
        cout << "\nQue desea modificar?\n";
        cout << "1.Cedula 2.Nombre 3.Ap1 4.Ap2 5.Servicio 6.Factura 7.Monto 8.PagoCliente 9.Salir\n";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1:
                getline(cin, cedula[idx]);
                break;

            case 2:
                getline(cin, nombre[idx]);
                nombre[idx] = aMayusculas(nombre[idx]);
                break;

            case 3:
                getline(cin, apellido1[idx]);
                apellido1[idx] = aMayusculas(apellido1[idx]);
                break;

            case 4:
                getline(cin, apellido2[idx]);
                apellido2[idx] = aMayusculas(apellido2[idx]);
                break;

            case 5:
                cin >> tipoServicio[idx];
                cin.ignore();
                recalcularMontos(idx);
                break;

            case 6:
                getline(cin, numeroFactura[idx]);
                break;

            case 7:
                cin >> montoPagar[idx];
                cin.ignore();
                recalcularMontos(idx);
                break;

            case 8:
                cin >> montoPagaCliente[idx];
                cin.ignore();
                recalcularMontos(idx);
                break;
        }
    } while (opcion != 9);

    cout << "\nModificado.\n";
    mostrarPagoEnIndice(idx);
    pausarPantalla();
}

// ---------------------------------------------------
void recalcularMontos(int idx) {
    montoComision[idx] = calcularComision(tipoServicio[idx], montoPagar[idx]);
    montoDeducido[idx] = montoPagar[idx] - montoComision[idx];

    if (montoPagaCliente[idx] >= montoPagar[idx])
        vuelto[idx] = montoPagaCliente[idx] - montoPagar[idx];
    else
        vuelto[idx] = 0;
}

// ---------------------------------------------------
void eliminarPagos() {
    if (contador == 0) {
        cout << "\nNo hay pagos registrados.\n";
        pausarPantalla();
        return;
    }

    int num;
    cout << "\nIngrese el numero de pago a eliminar: ";
    cin >> num;
    cin.ignore();

    int idx = buscarIndicePorNumeroPago(num);
    if (idx == -1) {
        cout << "Pago no existe.\n";
        pausarPantalla();
        return;
    }

    char resp;
    cout << "Seguro desea eliminar? (S/N): ";
    cin >> resp;

    if (resp == 'S' || resp == 's') {
        for (int i = idx; i < contador - 1; i++) {
            numeroPago[i] = numeroPago[i+1];
            fecha[i] = fecha[i+1];
            hora[i] = hora[i+1];
            cedula[i] = cedula[i+1];
            nombre[i] = nombre[i+1];
            apellido1[i] = apellido1[i+1];
            apellido2[i] = apellido2[i+1];
            numeroCaja[i] = numeroCaja[i+1];
            tipoServicio[i] = tipoServicio[i+1];
            numeroFactura[i] = numeroFactura[i+1];
            montoPagar[i] = montoPagar[i+1];
            montoComision[i] = montoComision[i+1];
            montoDeducido[i] = montoDeducido[i+1];
            montoPagaCliente[i] = montoPagaCliente[i+1];
            vuelto[i] = vuelto[i+1];
        }
        contador--;
        cout << "Eliminado.\n";
    }

    pausarPantalla();
}

// ---------------------------------------------------
void submenuReportes() {
    int opcion;
    do {
        cout << "\n--- Submenu Reportes ---\n";
        cout << "1. Todos los pagos\n";
        cout << "2. Pagos por servicio\n";
        cout << "3. Pagos por caja\n";
        cout << "4. Comisiones totales\n";
        cout << "5. Salir\n";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1: verTodosLosPagos(); break;
            case 2: verPagosPorTipoServicio(); break;
            case 3: verPagosPorCodigoCaja(); break;
            case 4: verDineroComisionadoPorServicios(); break;
        }
    } while (opcion != 5);
}



// ---------------------------------------------------
int buscarIndicePorNumeroPago(int num) {
    for (int i = 0; i < contador; i++)
        if (numeroPago[i] == num)
            return i;
    return -1;
}

// ---------------------------------------------------
void mostrarPagoEnIndice(int idx) {

    int y = 8;  

   
    gotoxy(1, y);    cout << "Pago";
    gotoxy(7, y);    cout << "Fecha/Hora";
    gotoxy(28, y);   cout << "Ced";
    gotoxy(36, y);   cout << "Nombre y Apellidos";
    gotoxy(60, y);   cout << "Caja";
    gotoxy(66, y);   cout << "Servicio";
    gotoxy(76, y);   cout << "Factu";
    gotoxy(82, y);   cout << "Monto";
    gotoxy(93, y);   cout << "Comision";
    gotoxy(104, y);  cout << "Vuelto";

    
    y = 10;

    gotoxy(1, y);    cout << numeroPago[idx];
    gotoxy(7, y);    cout << fecha[idx] << " " << hora[idx];
    gotoxy(28, y);   cout << cedula[idx];

    gotoxy(36, y);
    cout << nombre[idx] << " " << apellido1[idx] << " " << apellido2[idx];

    gotoxy(60, y);   cout << numeroCaja[idx];
    gotoxy(66, y);   cout << tipoServicio[idx];
    gotoxy(76, y);   cout << numeroFactura[idx];

    gotoxy(82, y);   cout << fixed << setprecision(2) << montoPagar[idx];
    gotoxy(93, y);   cout << fixed << setprecision(2) << montoComision[idx];
    gotoxy(104, y);  cout << fixed << setprecision(2) << vuelto[idx];
}





// ---------------------------------------------------
void verTodosLosPagos() {
    if (contador == 0) {
        cout << "No hay pagos.\n";
        pausarPantalla();
        return;
    }

    system("cls");

  
    for (int i = 0; i < contador; i++) {
        mostrarPagoEnIndice(i);
    }

    pausarPantalla();
}


// ---------------------------------------------------
void verPagosPorTipoServicio() {
    if (contador == 0) {
        cout << "No hay pagos.\n";
        pausarPantalla();
        return;
    }

    int tipo;
    cout << "Tipo (1 Luz, 2 Tel, 3 Agua): ";
    cin >> tipo;

    for (int i = 0; i < contador; i++)
        if (tipoServicio[i] == tipo)
            mostrarPagoEnIndice(i);

    pausarPantalla();
}

// ---------------------------------------------------
void verPagosPorCodigoCaja() {
    if (contador == 0) {
        cout << "No hay pagos.\n";
        pausarPantalla();
        return;
    }

    int caja;
    cout << "Caja (1-3): ";
    cin >> caja;

    for (int i = 0; i < contador; i++)
        if (numeroCaja[i] == caja)
            mostrarPagoEnIndice(i);

    pausarPantalla();
}

// ---------------------------------------------------
void verDineroComisionadoPorServicios() {
    double luz=0, tel=0, agua=0;

    for (int i = 0; i < contador; i++) {
        if (tipoServicio[i] == 1) luz += montoComision[i];
        if (tipoServicio[i] == 2) tel += montoComision[i];
        if (tipoServicio[i] == 3) agua += montoComision[i];
    }

    cout << fixed << setprecision(2);
    cout << "Total Luz: " << luz << "\n";
    cout << "Total Tel: " << tel << "\n";
    cout << "Total Agua: " << agua << "\n";

    pausarPantalla();
}

// ---------------------------------------------------
void pausarPantalla() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore();
}

// ---------------------------------------------------
double calcularComision(int tipo, double monto) {
    if (tipo == 1) return monto * 0.04;
    if (tipo == 2) return monto * 0.055;
    if (tipo == 3) return monto * 0.065;
    return 0;
}

// ---------------------------------------------------
void obtenerFechaHoraActual(string &f, string &h) {
    time_t t = time(NULL);
    tm *tm_local = localtime(&t);

    char bufFecha[20], bufHora[20];

    sprintf(bufFecha, "%02d/%02d/%04d",
            tm_local->tm_mday, tm_local->tm_mon + 1, tm_local->tm_year + 1900);

    sprintf(bufHora, "%02d:%02d:%02d",
            tm_local->tm_hour, tm_local->tm_min, tm_local->tm_sec);

    f = bufFecha;
    h = bufHora;
}


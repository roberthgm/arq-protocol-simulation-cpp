#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// -- Configuración --------------------------
const int MAX_INTENTOS = 3;
const int TIMEOUT      = 2;  // segundos (simulado)

// -- Receptor -------------------------------
string receptor(string paquete) {
    int dado = rand() % 100;

    if (dado < 30) {
        cout << "  [RECEPTOR] Paquete perdido (sin respuesta)\n";
        return "NONE";
    } else if (dado < 45) {
        cout << "  [RECEPTOR] Paquete con errores ? NACK\n";
        return "NACK";
    } else {
        cout << "  [RECEPTOR] Paquete OK ? ACK\n";
        return "ACK";
    }
}

// -- Emisor ---------------------------------
bool emisor(string paquete) {
    for (int i = 1; i <= MAX_INTENTOS; i++) {
        cout << "\n[EMISOR] Intento " << i << "/" << MAX_INTENTOS
             << " ? enviando '" << paquete << "'\n";

        string respuesta = receptor(paquete);

        if (respuesta == "ACK") {
            cout << "[EMISOR] ACK recibido ?  entrega exitosa\n";
            return true;

        } else if (respuesta == "NACK") {
            cout << "[EMISOR] NACK  reintentando...\n";

        } else {
            cout << "[EMISOR] Timeout (" << TIMEOUT << "s)  reintentando...\n";
        }
    }

    cout << "[EMISOR] Máximo de intentos  FALLIDO ?\n";
    return false;
}

// -- Main ------------------------------------
int main() {
    srand(time(0));

    string paquetes[] = {"Hola", "Datos", "Fin"};
    int n = 3;

    for (int i = 0; i < n; i++) {
        cout << "\n========================================\n";
        cout << "  Transmitiendo: '" << paquetes[i] << "'\n";
        cout << "========================================\n";

        bool ok = emisor(paquetes[i]);
        cout << "  Resultado: " << (ok ? "ENTREGADO" : "FALLIDO") << "\n";
    }

    return 0;
}

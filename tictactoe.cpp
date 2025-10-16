#include <iostream>
using namespace std;

void inicializarTablero(char tablero[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            tablero[i][j] = ' ';
        }
    }
}

void mostrarTablero(char tablero[3][3]) {
    cout << "\n";
    int contador = 1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tablero[i][j] == ' ')
                cout << " " << contador;
            else
                cout << " " << tablero[i][j];

            if (j < 2)
                cout << " |";
            contador++;
        }
        cout << endl;
        if (i < 2)
            cout << "-----------" << endl;
    }
    cout << "\n";
}

bool movimientoValido(char tablero[3][3], int posicion) {
    if (posicion < 1 || posicion > 9)
        return false;

    int fila = (posicion - 1) / 3;
    int columna = (posicion - 1) % 3;

    return tablero[fila][columna] == ' ';
}

void realizarMovimiento(char tablero[3][3], int posicion, char jugador) {
    int fila = (posicion - 1) / 3;
    int columna = (posicion - 1) % 3;
    tablero[fila][columna] = jugador;
}

bool verificarVictoria(char tablero[3][3], char jugador) {
    for (int i = 0; i < 3; i++) {
        if (tablero[i][0] == jugador && tablero[i][1] == jugador && tablero[i][2] == jugador)
            return true;
    }
    for (int j = 0; j < 3; j++) {
        if (tablero[0][j] == jugador && tablero[1][j] == jugador && tablero[2][j] == jugador)
            return true;
    }
    if (tablero[0][0] == jugador && tablero[1][1] == jugador && tablero[2][2] == jugador)
        return true;
    if (tablero[0][2] == jugador && tablero[1][1] == jugador && tablero[2][0] == jugador)
        return true;

    return false;
}

bool verificarEmpate(char tablero[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tablero[i][j] == ' ')
                return false;
        }
    }
    return true;
}

int main() {
    char tablero[3][3];
    char jugadorActual;
    int posicion;
    bool juegoActivo;
    char opcion;

    do {
        inicializarTablero(tablero);
        jugadorActual = 'X';
        juegoActivo = true;

        cout << "\n=== TIC-TAC-TOE (3 EN LINEA) ===" << endl;
        cout << "Jugador 1: X" << endl;
        cout << "Jugador 2: O" << endl;

        while (juegoActivo) {
            mostrarTablero(tablero);
            cout << "Turno del jugador " << jugadorActual << endl;
            cout << "Elige una posición (1-9): ";
            cin >> posicion;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada inválida. Ingresa un número del 1 al 9.\n";
                continue;
            }

            if (!movimientoValido(tablero, posicion)) {
                cout << "Movimiento no válido. Intenta otra casilla.\n";
                continue;
            }

            realizarMovimiento(tablero, posicion, jugadorActual);

            if (verificarVictoria(tablero, jugadorActual)) {
                mostrarTablero(tablero);
                cout << "¡Jugador " << jugadorActual << " ha ganado!" << endl;
                juegoActivo = false;
            } else if (verificarEmpate(tablero)) {
                mostrarTablero(tablero);
                cout << " ¡Empate!" << endl;
                juegoActivo = false;
            } else {
                jugadorActual = (jugadorActual == 'X') ? 'O' : 'X';
            }
        }
    
        do {
            cout << "\n¿Deseas jugar otra vez? (s/n): ";
            cin >> opcion;
            
            if (opcion != 's' && opcion != 'S' && opcion != 'n' && opcion != 'N') {
                cout << "Opción inválida. Por favor ingresa 's' para Sí o 'n' para No.\n";
            }
        } while (opcion != 's' && opcion != 'S' && opcion != 'n' && opcion != 'N');
        
    } while (opcion == 's' || opcion == 'S');
    
    cout << "\nFin del juego. ¡Gracias por jugar!\n";
    return 0;
}
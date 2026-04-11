#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <random>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <thread>
#include <vector>

using namespace std;

map<string, int> jugadores;

struct persona {
private:
  int vida;
  int defensa;
  int magia;
  int oro;

public:
  persona(int x, int y, int z, int a) : vida(x), defensa(y), magia(z), oro(a) {}

  int vervida() { return vida; }
  int verdefensa() { return defensa; }
  int vermagia() { return magia; }
  int veroro() { return oro; }

  void gastaroro(int x) { oro = oro - x; }

  void agregarmoneda(int x) { oro = oro + x; }

  void daño(int x, bool &estado, bool &gcertero) {
    if (gcertero == true) {
      cout << "Se utilizo golpe certero " << endl;
      defensa = defensa - 100;
      vida = vida - 100;
      gcertero = false;
    } else {
      defensa = defensa - x;
      if (defensa < x) {
        vida = vida - defensa;
        defensa = 0;
        cout << "Se realizo el ataque con exito " << endl;
        if (estado == true) {
          vida = vida - 5;
          cout << "Veneno activo " << endl;
        }
      }
    }
    cout << "Vida restante: " << vervida() << endl;
  }

  void agregarvida() { vida = vida + 20; }
  void agregarescudo() { defensa = defensa + 20; }
};

struct inventario {
private:
  int pescudo;
  int pvida;
  int pmagia;
  int veneno;
  int gcertero;

public:
  inventario(int x, int y, int z, int a, int b)
      : pescudo(x), pvida(y), pmagia(z), veneno(a), gcertero(b) {}

  int verpescudo() { return pescudo; };

  void comprarescudo() {
    pescudo = pescudo + 1;
    cout << "Se agrego una posima de escudo " << endl;
  }

  int verpvida() { return pvida; };

  void comprarvida() {
    pvida = pvida + 1;
    cout << "Se agrego una posima de vida " << endl;
  }

  int verpmagia() { return pmagia; };

  void comprarmagia() {
    pmagia = pmagia + 1;
    cout << "Se agrego una posima de magia " << endl;
  }

  void comprarveneno() {
    veneno = veneno + 1;
    cout << " Se adquirio veneno " << endl;
  }
  int verveneno() { return veneno; };

  void comprargcertero() {
    gcertero = gcertero + 1;
    cout << "Se adquirio Golpe certero " << endl;
  }

  void usarpvida(int x, vector<unique_ptr<persona>> &vec1) {
    pvida = pvida - 1;
    cout << "Se uso una pocion de vida " << endl;
    vec1[x]->agregarvida();
  }

  void usarpescudo(int x, vector<unique_ptr<persona>> &vec1) {
    pescudo = pescudo - 1;
    cout << "Se uso posion de escudo " << endl;
    vec1[x]->agregarescudo();
  }

  void quitargcertero() { gcertero = gcertero - 1; }
};

enum estados {
  ataque2,
  ataque1,
  defensa1,
  defensa2,
};

void inicio(string &x);
void secuencia1(string &x);
void secuencia2(int &x);
void juego(int &x, int &puntaje);
void atacar(vector<unique_ptr<persona>> &vec, bool &estado, bool &gcertero,
            vector<unique_ptr<persona>> &vec1, int x, int &puntaje);
void tienda(int x, vector<unique_ptr<inventario>> &vecinv,
            vector<unique_ptr<persona>> &vec1, bool &estado, bool &a,
            bool &gcertero);
void usarmagia(int x, vector<unique_ptr<inventario>> &vecinv,
               vector<unique_ptr<persona>> &vec1, bool &a);
void veritems(int x, vector<unique_ptr<inventario>> &vecinv,
              vector<unique_ptr<persona>> &vec1, bool &estado, bool &a);
void finjuego(string &y, int puntaje);
void mostrar_mejores_puntajes();

int main() {
  string nombre_usuario;
  int dificultad;
  int puntaje = 0;

  inicio(nombre_usuario);
  secuencia1(nombre_usuario);
  secuencia2(dificultad);
  juego(dificultad, puntaje);
  finjuego(nombre_usuario, puntaje);

  return 0;
}

void mostrar_mejores_puntajes() {
  if (jugadores.empty())
    return;
  vector<pair<string, int>> r(jugadores.begin(), jugadores.end());
  sort(r.begin(), r.end(),
       [](const pair<string, int> &a, const pair<string, int> &b) {
         return a.second > b.second;
       });

  cout << "\n=== TABLA DE MEJORES PUNTAJES ===" << endl;
  int l = min((int)r.size(), 5);
  for (int i = 0; i < l; ++i) {
    cout << i + 1 << ". " << r[i].first << " - " << r[i].second << " pts"
         << endl;
  }
  cout << "=================================\n" << endl;
}

void inicio(string &x) {
  system("cls");
  cout << " Bienvenidos al sistema de combate por turnos\n Ingrese su nombre "
          "para ingresar: "
       << endl;
  getline(cin, x);
}

void secuencia1(string &x) {
  system("cls");
  ifstream archivo("puntuacion.bin", ios::binary);
  cout << " Bienvenido(a) " << x << "\n" << endl;
  this_thread::sleep_for(chrono::milliseconds(500));

  if (archivo.is_open()) {
    while (archivo.peek() != EOF) {
      size_t l;
      if (!archivo.read(reinterpret_cast<char *>(&l), sizeof(l)))
        break;
      string n = "";
      for (size_t i = 0; i < l; ++i) {
        int a;
        archivo.read(reinterpret_cast<char *>(&a), sizeof(a));
        n += static_cast<char>(a);
      }
      int p;
      archivo.read(reinterpret_cast<char *>(&p), sizeof(p));
      jugadores[n] = p;
    }
    archivo.close();

    if (jugadores.count(x)) {
      cout << "Tu puntaje acumulado es de: " << jugadores[x] << " puntos."
           << endl;
    } else {
      cout << "Eres un jugador nuevo. ¡Tu puntaje empieza desde 0!" << endl;
    }
  } else {
    cout << "Aun no existen datos en el historial binario." << endl;
  }
  this_thread::sleep_for(chrono::milliseconds(1000));

  mostrar_mejores_puntajes();

  cout << " Presione ENTER para continuar " << endl;
  cin.get();
}

void secuencia2(int &x) {
  system("cls");
  cout << "Seleccione la dificultad a elegir " << endl;
  cout << "1. Facil\n2. Normal\n3. Dificil\n4. E.X\n5. Personalizado" << endl;
  string s;
  cin >> s;
  try {
    x = stoi(s);
  } catch (...) {
    x = 1;
  }
}

void juego(int &x, int &puntaje) {
  vector<unique_ptr<persona>> aliados;
  vector<unique_ptr<persona>> enemigos;
  vector<unique_ptr<inventario>> invaliados;
  vector<unique_ptr<inventario>> invenemigos;
  int y, z, defecto = 3, eleccion;
  bool estadoaliado = false, estadoenemigo = false, continuidad = false;
  bool gcerteroal = false, gcerteroene = false;
  float a, b;

  if (x == 1) {
    a = 1;
    b = 1;
  } else if (x == 2) {
    a = 0.80;
    b = 0.80;
  } else if (x == 3) {
    a = 0.60;
    b = 0.60;
  } else if (x == 4) {
    a = 0.40;
    b = 0.40;
  } else {
    a = 1;
    b = 1;
  }

  if (x == 5) {
    system("cls");
    cout << "Ingrese cuantos aliados y enemigos para la batalla " << endl;
    cout << "Aliados: ";
    string s;
    cin >> s;
    try {
      y = stoi(s);
    } catch (...) {
      y = 1;
    }
    cout << "Enemigos: ";
    cin >> s;
    try {
      z = stoi(s);
    } catch (...) {
      z = 1;
    }

    for (int i = 0; i < y; i++) {
      aliados.push_back(make_unique<persona>(100, 100, 50, 50));
      invaliados.push_back(make_unique<inventario>(0, 0, 0, 0, 0));
    }
    for (int i = 0; i < z; i++) {
      enemigos.push_back(make_unique<persona>(100, 100, 50, 50));
      invenemigos.push_back(make_unique<inventario>(0, 0, 0, 0, 0));
    }
  } else {
    for (int i = 0; i < defecto; i++) {
      aliados.push_back(make_unique<persona>(100, 100, 50, 50));
      invaliados.push_back(make_unique<inventario>(0, 0, 0, 0, 0));
    }
    for (int i = 0; i < defecto; i++) {
      enemigos.push_back(make_unique<persona>(100, 100, 50, 50));
      invenemigos.push_back(make_unique<inventario>(0, 0, 0, 0, 0));
    }
  }

  system("cls");
  cout << "\nEl juego esta por comenzar...\nPresione ENTER para "
          "continuar"
       << endl;
  cin.ignore();
  cin.get();

  system("cls");
  cout << "¡Comienza el combate por turnos!" << endl;
  this_thread::sleep_for(chrono::milliseconds(1500));

  random_device rd;
  mt19937 gen(rd());

  while (!aliados.empty() && !enemigos.empty()) {
    // TURNO DE ALIADOS
    for (size_t j = 0; j < aliados.size(); j++) {
      if (enemigos.empty())
        break;
      do {
        continuidad = false;
        system("cls");
        cout << "\n===================================" << endl;
        cout << "        TURNO DE ALIADOS" << endl;
        cout << "===================================" << endl;
        cout << "\n-- Aliado N." << j + 1 << " --" << endl;
        cout << "Vida: " << aliados[j]->vervida()
             << " | Defensa: " << aliados[j]->verdefensa()
             << " | Magia: " << aliados[j]->vermagia()
             << " | Oro: " << aliados[j]->veroro() << endl;

        cout << "\nOponentes:" << endl;
        for (size_t k = 0; k < enemigos.size(); k++) {
          cout << "  Enemigo N." << k + 1
               << " -> Vida: " << enemigos[k]->vervida()
               << " | Def: " << enemigos[k]->verdefensa() << endl;
        }

        cout << "\nOpciones:\n1. Atacar\n2. Tienda\n3. Usar Item\n4. Usar "
                "Magia\nElige: ";
        string s;
        cin >> s;
        try {
          eleccion = stoi(s);
        } catch (const std::invalid_argument &e) {
          eleccion = -1;
        }

        switch (eleccion) {
        case 1:
          atacar(enemigos, estadoenemigo, gcerteroal, aliados, j, puntaje);
          break;
        case 2:
          tienda(j, invaliados, aliados, estadoaliado, continuidad, gcerteroal);
          break;
        case 3:
          veritems(j, invaliados, aliados, estadoaliado, continuidad);
          break;
        case 4:
          usarmagia(j, invaliados, aliados, continuidad);
          break;
        default:
          cout << "Opción inválida. Intenta nuevamente.\n";
          this_thread::sleep_for(chrono::milliseconds(1500));
          continuidad = true;
          break;
        }
      } while (continuidad == true);
    }

    // Limpiar Enemigos Muertos
    for (int i = 0; i < (int)enemigos.size();) {
      if (enemigos[i]->vervida() <= 0) {
        enemigos.erase(enemigos.begin() + i);
        invenemigos.erase(invenemigos.begin() + i);
      } else {
        i++;
      }
    }

    if (enemigos.empty()) {
      cout << "\n¡Has destruido a todos los enemigos!" << endl;
      this_thread::sleep_for(chrono::milliseconds(2500));
      break;
    }

    // TURNO DE ENEMIGOS
    system("cls");
    cout << "\n===================================" << endl;
    cout << "        TURNO DE ENEMIGOS" << endl;
    cout << "===================================" << endl;
    this_thread::sleep_for(chrono::milliseconds(1000));

    for (size_t j = 0; j < enemigos.size(); j++) {
      if (aliados.empty())
        break;
      cout << "\nTurno de enemigo N." << j + 1 << "..." << endl;
      this_thread::sleep_for(chrono::milliseconds(1000));

      int estadobot;
      if (enemigos[j]->vervida() == 100 &&
          enemigos[j]->verdefensa() >= 50 * a) {
        estadobot = ataque2;
      } else if (enemigos[j]->vervida() == 100 &&
                 enemigos[j]->verdefensa() > 0) {
        estadobot = ataque1;
      } else if (enemigos[j]->vervida() >= 50 * b &&
                 enemigos[j]->verdefensa() == 0) {
        estadobot = defensa1;
      } else {
        estadobot = defensa2;
      }

      int probabilidad_tienda;
      if (estadobot == ataque2)
        probabilidad_tienda = 10;
      else if (estadobot == ataque1)
        probabilidad_tienda = 25;
      else if (estadobot == defensa1)
        probabilidad_tienda = 50;
      else
        probabilidad_tienda = 80;

      uniform_int_distribution<> dist1(1, 100);
      uniform_int_distribution<> dist2(0, aliados.size() - 1);
      int probene;
      bool rep_bot = false;

      do {
        rep_bot = false;
        probene = dist2(gen);
        int rand_val = dist1(gen);

        if (enemigos[j]->veroro() >= 5 && rand_val <= probabilidad_tienda) {
          if (rand_val <= probabilidad_tienda / 2) {
            invenemigos[j]->comprarescudo();
            enemigos[j]->gastaroro(5);
          } else {
            invenemigos[j]->comprarvida();
            enemigos[j]->gastaroro(5);
          }
          this_thread::sleep_for(chrono::milliseconds(1000));
          rep_bot = true;
        } else {
          cout << "¡El enemigo ataca al aliado N." << probene + 1 << "!"
               << endl;
          this_thread::sleep_for(chrono::milliseconds(1000));
          aliados[probene]->daño(15, estadoenemigo, gcerteroene);
          this_thread::sleep_for(chrono::milliseconds(1500));
        }
      } while (rep_bot);
    }

    for (int i = 0; i < (int)aliados.size();) {
      if (aliados[i]->vervida() <= 0) {
        aliados.erase(aliados.begin() + i);
        invaliados.erase(invaliados.begin() + i);
      } else {
        i++;
      }
    }

    if (aliados.empty()) {
      cout << "\n¡Todos tus aliados han muerto!" << endl;
      this_thread::sleep_for(chrono::milliseconds(2500));
      break;
    }
  }
}

void atacar(vector<unique_ptr<persona>> &vec, bool &estado, bool &gcertero,
            vector<unique_ptr<persona>> &vec1, int x, int &puntaje) {
  int daño, opcion;
  random_device rd;
  mt19937 gen(rd());
  uniform_int_distribution<> ataque(1, 20);

  cout << "\nElija al oponente a atacar: \n";
  for (size_t i = 0; i < vec.size(); i++) {
    cout << "  Enemigo N." << i + 1 << " -> Vida: " << vec[i]->vervida()
         << endl;
  }
  cout << "Eleccion: ";

  string s;
  cin >> s;
  try {
    opcion = stoi(s);
    daño = ataque(gen);
    cout << "¡Ataque lanzado! Daño causado: " << daño << endl;
    this_thread::sleep_for(chrono::milliseconds(800));
    vec.at(opcion - 1)->daño(daño, estado, gcertero);
    vec1[x]->agregarmoneda(1);
    puntaje += 10;
    cout << "Se sumaron +10 puntos. (Puntaje actual: " << puntaje << ")\n"
         << endl;
    this_thread::sleep_for(chrono::milliseconds(2000));
  } catch (...) {
    cout << "Valor inválido o fuera de rango. ¡Desperdiciaste tu turno de "
            "ataque!\n";
    this_thread::sleep_for(chrono::milliseconds(2000));
  }
}

void tienda(int x, vector<unique_ptr<inventario>> &vecinv,
            vector<unique_ptr<persona>> &vec1, bool &estado, bool &a,
            bool &gcertero) {
  int y;
  do {
    system("cls");
    cout << "\n--- TIENDA ---" << endl;
    cout << "1. Posima de escudo (5 de oro)\n2. Posima de vida (5 de oro)\n3. "
            "Posima de magia (5 de oro)\n"
         << "4. Veneno (15 de oro)\n5. Golpe Certero (20 de oro)\n6. "
            "Regresar\nEleccion: ";
    string s;
    cin >> s;
    try {
      y = stoi(s);
    } catch (...) {
      y = -1;
    }

    switch (y) {
    case 1:
      if (vec1[x]->veroro() >= 5) {
        vecinv[x]->comprarescudo();
        vec1[x]->gastaroro(5);
      } else {
        cout << "Monedas insuficientes" << endl;
      }
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    case 2:
      if (vec1[x]->veroro() >= 5) {
        vecinv[x]->comprarvida();
        vec1[x]->gastaroro(5);
      } else {
        cout << "Monedas insuficientes" << endl;
      }
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    case 3:
      if (vec1[x]->veroro() >= 5) {
        vecinv[x]->comprarmagia();
        vec1[x]->gastaroro(5);
      } else {
        cout << "Monedas insuficientes" << endl;
      }
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    case 4:
      if (vecinv[x]->verveneno() >= 1) {
        cout << "Ya compraste la habilidad veneno.\n";
      } else if (vec1[x]->veroro() >= 15) {
        vecinv[x]->comprarveneno();
        estado = true;
        vec1[x]->gastaroro(15);
      } else {
        cout << "Monedas insuficientes" << endl;
      }
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    case 5:
      if (vec1[x]->veroro() >= 20) {
        vecinv[x]->comprargcertero();
        gcertero = true;
        vec1[x]->gastaroro(20);
      } else {
        cout << "Monedas insuficientes" << endl;
      }
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    case 6:
      a = true;
      break;
    default:
      cout << "Opción fuera de rango." << endl;
      this_thread::sleep_for(chrono::milliseconds(1200));
      break;
    }
  } while (y != 6 && !a);
}

void usarmagia(int x, vector<unique_ptr<inventario>> &vecinv,
               vector<unique_ptr<persona>> &vec1, bool &a) {
  system("cls");
  int y;
  cout << "\n--- MAGIA ---\n1. Revivir compañero (20 de magia)\n2. "
          "Regresar\nEleccion: ";
  string s;
  cin >> s;
  try {
    y = stoi(s);
  } catch (...) {
    y = -1;
  }

  if (y == 1) {
    if (vecinv[x]->verpmagia() >= 20) {
      vec1.push_back(make_unique<persona>(100, 100, 50, 50));
      cout << "¡Se ha revivido a un compañero!" << endl;
    } else {
      cout << "No posees la magia necesaria (20 requeridos)." << endl;
    }
    this_thread::sleep_for(chrono::milliseconds(1500));
  } else if (y == 2) {
    a = true;
  } else {
    cout << "Opción inválida." << endl;
    this_thread::sleep_for(chrono::milliseconds(1500));
  }
}

void veritems(int x, vector<unique_ptr<inventario>> &vecinv,
              vector<unique_ptr<persona>> &vec1, bool &estado, bool &a) {
  int y;
  do {
    system("cls");
    cout << "\n--- ITEMS ---" << endl;
    cout << " P. de escudo: " << vecinv[x]->verpescudo()
         << " | P. de vida: " << vecinv[x]->verpvida() << endl;
    cout << " Magia actual: " << vec1[x]->vermagia()
         << " | Veneno estado: " << (estado ? "Activo" : "Inactivo") << endl;
    cout << "\nUsar pocion de:\n1. P. de escudo\n2. P. de vida\n3. "
            "Regresar\nEleccion: ";

    string s;
    cin >> s;
    try {
      y = stoi(s);
    } catch (...) {
      y = -1;
    }

    if (y == 1) {
      if (vecinv[x]->verpescudo() > 0)
        vecinv[x]->usarpescudo(x, vec1);
      else
        cout << "No tienes pociones de escudo." << endl;
      this_thread::sleep_for(chrono::milliseconds(1500));
    } else if (y == 2) {
      if (vecinv[x]->verpvida() > 0)
        vecinv[x]->usarpvida(x, vec1);
      else
        cout << "No tienes pociones de vida." << endl;
      this_thread::sleep_for(chrono::milliseconds(1500));
    } else if (y == 3) {
      a = true;
    } else {
      cout << "Opcion invalida." << endl;
      this_thread::sleep_for(chrono::milliseconds(1500));
    }
  } while (y != 3 && !a);
}

void finjuego(string &x, int puntaje) {
  system("cls");
  cout << "\n=============================================" << endl;
  cout << "El juego ha finalizado. Puntuacion obtenida: " << puntaje << endl;
  cout << "=============================================\n" << endl;
  jugadores[x] += puntaje;

  ofstream archivo("puntuacion.bin", ios::binary);
  if (archivo.is_open()) {
    for (auto const &[n, p] : jugadores) {
      size_t l = n.length();
      archivo.write(reinterpret_cast<const char *>(&l), sizeof(l));
      for (char c : n) {
        int a = static_cast<int>(c);
        archivo.write(reinterpret_cast<const char *>(&a), sizeof(a));
      }
      archivo.write(reinterpret_cast<const char *>(&p), sizeof(p));
    }
    archivo.close();
    cout << "Puntaje guardado exitosamente en archivo binario." << endl;
  }

  this_thread::sleep_for(chrono::milliseconds(1500));
  mostrar_mejores_puntajes();

  cout << "\nPresione ENTER para salir del juego." << endl;
  cin.ignore();
  cin.get();
}

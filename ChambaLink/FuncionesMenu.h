#pragma once
#include <iostream>
#include <string>
#include "FuncionesInicio.h"
#include "RedProfesional.h"
#include "GestorArchivos.h"

using std::cout;
using std::string;

// Menu despues de iniciar sesion (individuo y empresa).
// Mismo estilo que FuncionesInicio.h: funciones sueltas y posiciones fijas.
//
// Distribucion (30 filas x 120 columnas):
//   filas 0-5   logo pequeno pintado      arriba a la derecha: fecha y notificaciones
//   filas 6-8   nombre, titular (o sector y distrito) e ID
//   fila 9      linea separadora
//   filas 11+   menu lateral con flecha en la columna 1
//   columnas 55 a 118, filas 11 a 25: zona de contenido de cada seccion
//   fila 28     pie con las teclas
//
// Cada funcion esta escrita antes de la que la usa.

// ======================= Partes comunes =======================

// Logo pequeno pintado: filas 0 a 5, columnas 1 a 60.
// 1 = terracota ("Link" y un eslabon), 2 = arena ("Chamba" y el otro eslabon), 0 = nada.
int logoPequeno[6][60] = {
    {0,0,0,0,0,2,2,2,2,0,0,0,0,2,2,2,2,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0},
    {0,0,0,0,2,0,0,0,0,2,0,0,2,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0},
    {0,1,1,1,1,0,0,0,0,2,0,0,2,0,0,0,0,0,2,2,2,0,0,0,2,2,0,0,2,2,2,2,0,0,2,2,2,0,0,0,2,2,0,0,1,0,0,0,0,1,0,1,1,1,0,0,1,0,0,1},
    {1,0,0,0,0,2,2,2,2,0,0,0,2,0,0,0,0,0,2,0,0,2,0,0,0,0,2,0,2,0,2,0,2,0,2,0,0,2,0,0,0,0,2,0,1,0,0,0,0,1,0,1,0,0,1,0,1,0,1,0},
    {1,0,0,0,0,1,0,0,0,0,0,0,2,0,0,0,0,0,2,0,0,2,0,2,2,2,2,0,2,0,2,0,2,0,2,0,0,2,0,2,2,2,2,0,1,0,0,0,0,1,0,1,0,0,1,0,1,1,1,0},
    {0,1,1,1,1,0,0,0,0,0,0,0,0,2,2,2,2,0,2,0,0,2,0,0,2,2,2,0,2,0,2,0,2,0,2,2,2,0,0,0,2,2,2,0,1,1,1,1,0,1,0,1,0,0,1,0,1,0,0,1}
};

void dibujarLogoPequeno() {
    for (int fila = 0; fila < 6; fila++) {
        for (int columna = 0; columna < 60; columna++) {
            if (logoPequeno[fila][columna] != 0) {
                ubicar(1 + columna, fila);
                if (logoPequeno[fila][columna] == 1) cout << COLOR_TERRACOTA;
                else cout << COLOR_ARENA;
                cout << ' ';
            }
        }
    }
    cout << COLOR_NORMAL;
    colorBlanco();
}

// Escribe un texto con un color de letra y vuelve al blanco de siempre.
void escribirColor(string texto, string color) {
    cout << color << texto << COLOR_NORMAL;
    colorBlanco();
}

// Barra de titulo de un panel: fondo terracota y letra clara.
void barraTitulo(int x, int y, int ancho, string texto) {
    ubicar(x, y);
    cout << COLOR_TERRACOTA << TEXTO_CLARO << "  " << texto << string(ancho - 2 - (int)texto.length(), ' ');
    cout << COLOR_NORMAL;
}

// Deja el cursor en la barra de titulo del panel de contenido con sus colores.
// El titulo que se escriba despues queda dentro de la barra hasta el separador.
void ubicarTitulo() {
    ubicar(55, 10);
    cout << COLOR_TERRACOTA << TEXTO_CLARO;
}

// Ruta de navegacion debajo del encabezado: Inicio > Empleos
void dibujarRuta(string seccion) {
    ubicar(1, 7); cout << COLOR_NORMAL << string(60, ' ');
    ubicar(1, 7);
    if (seccion == "") escribirColor("Inicio", TEXTO_ARENA);
    else {
        escribirColor("Inicio  >  ", TEXTO_GRIS);
        escribirColor(seccion, TEXTO_ARENA);
    }
    cout << COLOR_NORMAL;
}

// Iniciales sobre un cuadro terracota, como foto de perfil (3 filas x 7 columnas).
void dibujarAvatar(int x, int y, string nombre, string apellido) {
    string iniciales = "";
    if (nombre != "") iniciales += (char)toupper(nombre[0]);
    if (apellido != "") iniciales += (char)toupper(apellido[0]);
    for (int fila = 0; fila < 3; fila++) {
        ubicar(x, y + fila);
        cout << COLOR_TERRACOTA << TEXTO_CLARO << string(7, ' ');
    }
    ubicar(x + (7 - (int)iniciales.length()) / 2, y + 1);
    cout << COLOR_TERRACOTA << TEXTO_CLARO << iniciales;
    cout << COLOR_NORMAL;
}

// Contador con fondo de color: " 8 " terracota si hay algo nuevo, marron si es 0.
string chip(int numero) {
    return string(numero > 0 ? COLOR_TERRACOTA : COLOR_MARRON) + TEXTO_CLARO + " " + std::to_string(numero) + " " + COLOR_NORMAL;
}

// Flecha de la opcion elegida dentro de una seccion.
string flechaSeleccion() {
    return string(TEXTO_TERRACOTA) + "->" + COLOR_NORMAL;
}

// Estado de una postulacion con su color.
string estadoConColor(string estado) {
    string color = TEXTO_AMBAR;
    if (estado == "Aceptada") color = TEXTO_VERDE;
    else if (estado == "Rechazada") color = TEXTO_ERROR;
    else if (estado == "Revisada") color = TEXTO_GRIS;
    return color + "[" + estado + "]" + COLOR_NORMAL;
}

// Barra de compatibilidad pintada: 10 celdas, terracota las llenas y marron las vacias.
string barraPintada(int porcentaje) {
    int llenas = porcentaje / 10;
    return string(COLOR_TERRACOTA) + string(llenas, ' ') + COLOR_MARRON + string(10 - llenas, ' ')
        + COLOR_NORMAL + " " + std::to_string(porcentaje) + "%";
}

void dibujarPie() {
    ubicar(1, 28);
    teclaPie("FLECHAS", "moverse");
    teclaPie("ENTER", "abrir");
    teclaPie("ESC", "volver");
    ubicar(96, 28); escribirColor("ChambaLink  |  Grupo 1", TEXTO_LINEA);
}

// Panel del menu lateral (columnas 1 a 50) con su barra de titulo.
void dibujarPanelMenu() {
    borrarZona(1, 10, 50, 17);
    barraTitulo(1, 10, 50, "MENU");
}

// Dibuja una opcion del menu lateral en su fila.
// Elegida: marca terracota en la columna 2 y barra arena con letra oscura hasta la columna 48.
// No elegida: borra la marca y la barra, y deja el texto normal en la columna 5.
void dibujarOpcionMenu(int fila, string texto, bool elegida) {
    string relleno(44 - (int)texto.length(), ' ');
    ubicar(2, fila);
    if (elegida) {
        cout << COLOR_TERRACOTA << ' ';
        cout << COLOR_ARENA << TEXTO_OSCURO << "  " << texto << relleno << COLOR_NORMAL;
    }
    else {
        cout << COLOR_NORMAL << "   " << texto << relleno;
    }
}

// Borra la zona de contenido (columnas 53 a 119, filas 10 a 26). La fila 10 es la barra de titulo.
void limpiarZonaContenido() {
    borrarZona(53, 10, 67, 17);
    barraTitulo(53, 10, 67, "");
}

// Linea que separa el titulo del contenido.
void separador() {
    cout << COLOR_NORMAL << TEXTO_LINEA << LINEAS_ON;
    ubicar(55, 12); cout << string(63, 'q');
    cout << LINEAS_OFF << COLOR_NORMAL;
}

// Linea separadora que muestra el ordenamiento usado en la lista de abajo:
//   ---- (QuickSort por nombre) -----------------------------
void separadorConOrden(string ordenamiento) {
    separador();
    ubicar(55, 12); escribirColor(" " + ordenamiento + " ", TEXTO_GRIS);
}

// Error en rojo dentro de la zona de contenido.
// Devuelve true con ENTER (intentar de nuevo) y false con ESC (cancelar).
bool mostrarErrorZona(string mensaje) {
    colorRojo();
    ubicar(55, 22); cout << mensaje;
    colorBlanco();
    ubicar(55, 23); cout << "ENTER: intentar de nuevo     ESC: cancelar";
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER) return true;
        if (tecla == TECLA_ESC) return false;
    }
}

// ======================= Individuo: Mi perfil =======================

// Si el texto no cabe en el ancho, lo corta y termina en "..."
string recortar(string texto, int ancho) {
    if ((int)texto.length() <= ancho) return texto;
    return texto.substr(0, ancho - 3) + "...";
}

// Si un dato opcional esta vacio, se muestra "(no registrado)".
string valorOVacio(string valor) {
    if (valor == "") return "(no registrado)";
    return valor;
}

// Habilidades del usuario en una sola linea: "C++, SQL, Python"
string textoHabilidades(RedProfesional& red, int idUsuario) {
    const Usuario* usuario = red.buscarUsuario(idUsuario);
    if (usuario == nullptr) return "";
    string texto = "";
    usuario->paraCadaHabilidad([&texto](const Habilidad& h) {
        if (texto != "") texto = texto + ", ";
        texto = texto + h.getNombre();
        });
    return texto;
}

// Datos de un usuario. Solo lectura; ESC vuelve. La contrasena no se muestra.
// La usan "Mi perfil" y la empresa al ver un profesional.
void mostrarPerfil(RedProfesional& red, int idUsuario, string titulo) {
    const Usuario* usuario = red.buscarUsuario(idUsuario);
    if (usuario == nullptr) return;

    limpiarZonaContenido();
    ubicarTitulo(); cout << titulo << COLOR_NORMAL;
    separador();
    ubicar(55, 14); cout << "Nombre:";      ubicar(68, 14); cout << usuario->getNombre();
    ubicar(55, 15); cout << "Apellido:";    ubicar(68, 15); cout << usuario->getApellido();
    ubicar(55, 16); cout << "Titular:";     ubicar(68, 16); cout << valorOVacio(usuario->getTitular());
    ubicar(55, 17); cout << "Distrito:";    ubicar(68, 17); cout << valorOVacio(usuario->getUbicacion());
    ubicar(55, 18); cout << "Correo:";      ubicar(68, 18); cout << usuario->getCorreo();
    ubicar(55, 19); cout << "ID:";          ubicar(68, 19); cout << usuario->getId();
    ubicar(55, 20); cout << "Habilidades:"; ubicar(68, 20); cout << recortar(valorOVacio(textoHabilidades(red, idUsuario)), 50);
    ubicar(55, 21); cout << "Principal:";   ubicar(68, 21); cout << valorOVacio(usuario->habilidadPrincipal());
    ubicar(55, 22); cout << "Experiencia:"; ubicar(68, 22); cout << usuario->totalExperiencias() << " puesto(s), "
        << usuario->antiguedadTotalEnAnios(std::stoi(RedProfesional::fechaHoy().substr(0, 4))) << " anio(s) en total";

    while (leerTecla() != TECLA_ESC) {}
}

// Pide ENTER para confirmar o ESC para cancelar en la fila y.
bool confirmarZona(int y, string pregunta) {
    ubicar(55, y); cout << string(64, ' ');
    ubicar(55, y + 1); cout << string(64, ' ');
    ubicar(55, y); cout << pregunta;
    ubicar(55, y + 1); cout << "ENTER: confirmar     ESC: cancelar";
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER) return true;
        if (tecla == TECLA_ESC) return false;
    }
}

// ---------- Mis habilidades (Lista simple) ----------

void formularioHabilidad(RedProfesional& red, int idSesion) {
    string nombre, nivel;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "AGREGAR HABILIDAD";
        separador();
        ubicar(55, 14); cout << "Nombre:";
        ubicar(55, 16); cout << "Nivel:";
        ubicar(55, 17); cout << "(1 Basico  2 Intermedio  3 Avanzado  4 Experto)";

        if (!leerCampoEn(68, 14, RedProfesional::MAX_HABILIDAD, nombre)) return;
        if (!leerCampoEn(68, 16, 1, nivel)) return;

        int numero = 0;
        if (nivel != "") numero = nivel[0] - '0';
        if (red.agregarHabilidad(idSesion, nombre, numero)) {
            GestorArchivos::guardarTodo(red);
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Lista de habilidades, 8 por pagina. La ultima opcion es Agregar habilidad.
// ENTER sobre una habilidad la quita (se puede deshacer en Historial de acciones).
void seccionHabilidades(RedProfesional& red, int idSesion) {
    int seleccion = 0;
    int pagina = 0;
    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        Lista<Habilidad> lista;
        usuario->paraCadaHabilidad([&lista](const Habilidad& h) { lista.agregaFinal(h); });

        int total = (int)lista.longitud();
        int paginas = total == 0 ? 1 : (total + 7) / 8;
        if (pagina >= paginas) pagina = paginas - 1;
        int enPagina = total - pagina * 8;
        if (enPagina > 8) enPagina = 8;
        if (seleccion > enPagina) seleccion = enPagina;   // enPagina = opcion Agregar

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS HABILIDADES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separador();
        if (total == 0) { ubicar(58, 14); cout << "Aun no registras habilidades"; }

        string nombres[8];
        int i = 0;
        for (Habilidad& h : lista) {
            if (i >= pagina * 8 && i < pagina * 8 + 8) {
                int posicion = i - pagina * 8;
                nombres[posicion] = h.getNombre();
                ubicar(58, 14 + posicion); cout << recortar(h.getNombre(), 30);
                ubicar(92, 14 + posicion); cout << h.nivelToString();
            }
            i++;
        }
        ubicar(58, 23); cout << "Agregar habilidad";
        ubicar(55, seleccion < enPagina ? 14 + seleccion : 23); cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: quitar / agregar     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER) {
            if (seleccion == enPagina) formularioHabilidad(red, idSesion);
            else if (confirmarZona(24, "Quitar " + recortar(nombres[seleccion], 30) + "?")) {
                if (red.eliminarHabilidad(idSesion, nombres[seleccion])) GestorArchivos::guardarTodo(red);
            }
        }
    }
}

// ---------- Mi experiencia laboral (Lista doble) ----------

void formularioExperiencia(RedProfesional& red, int idSesion) {
    string empresa, cargo, inicio, fin;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "AGREGAR EXPERIENCIA";
        separador();
        ubicar(55, 14); cout << "Empresa:";
        ubicar(55, 16); cout << "Cargo:";
        ubicar(55, 18); cout << "Anio inicio:";
        ubicar(55, 20); cout << "Anio fin:";
        ubicar(55, 21); cout << "(vacio si es tu trabajo actual)";

        if (!leerCampoEn(69, 14, 40, empresa)) return;
        if (!leerCampoEn(69, 16, RedProfesional::MAX_CARGO, cargo)) return;
        if (!leerCampoEn(69, 18, 4, inicio)) return;
        if (!leerCampoEn(69, 20, 4, fin)) return;

        if (red.agregarExperiencia(idSesion, empresa, cargo, inicio, fin)) {
            GestorArchivos::guardarTodo(red);
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Historial laboral con el iterador de la lista doble, 4 puestos por pagina.
// La primera opcion cambia el sentido: mas reciente primero (--) o mas antiguo primero (++).
// ENTER sobre un puesto lo elimina (eliminaPos llega desde el extremo mas cercano).
void seccionExperiencia(RedProfesional& red, int idSesion) {
    bool recientePrimero = true;
    int seleccion = 0;   // 0 = cambiar orden, 1..4 = puestos, ultima = agregar
    int pagina = 0;
    int anioActual = std::stoi(RedProfesional::fechaHoy().substr(0, 4));
    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        int total = (int)usuario->totalExperiencias();
        int paginas = total == 0 ? 1 : (total + 3) / 4;
        if (pagina >= paginas) pagina = paginas - 1;
        int enPagina = total - pagina * 4;
        if (enPagina > 4) enPagina = 4;
        if (enPagina < 0) enPagina = 0;
        if (seleccion > enPagina + 1) seleccion = enPagina + 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MI EXPERIENCIA (" << total << ")   En curso: " << usuario->cantidadExperienciasActuales();
        if (paginas > 1) cout << "   Pag. " << pagina + 1 << "/" << paginas << " (<- ->)";
        separadorConOrden("Lista doble ordenada por anio de inicio");
        ubicar(58, 13); cout << "Orden: " << (recientePrimero ? "mas reciente primero (iterador --)" : "mas antiguo primero (iterador ++)");
        if (total == 0) { ubicar(58, 15); cout << "Aun no registras experiencia laboral"; }

        // posiciones[] guarda la posicion real en la lista (0 = mas antiguo) para eliminar.
        int posiciones[4] = { 0, 0, 0, 0 };
        int i = 0;
        usuario->paraCadaExperiencia([&](const ExperienciaLaboral& e) {
            if (i >= pagina * 4 && i < pagina * 4 + 4) {
                int fila = i - pagina * 4;
                int y = 15 + fila * 2;
                posiciones[fila] = recientePrimero ? total - 1 - i : i;
                ubicar(58, y); cout << recortar(e.getCargo() + " - " + e.getNombreEmpresa(), 58);
                ubicar(60, y + 1); cout << e.getAnioInicio() << " - ";
                if (e.esActual()) cout << "Actual"; else cout << e.getAnioFin();
                cout << "  (" << e.duracionEnAnios(anioActual) << " anios)";
            }
            i++;
            }, recientePrimero);

        ubicar(58, 23); cout << "Agregar experiencia";
        int filaFlecha = 13;
        if (seleccion >= 1 && seleccion <= enPagina) filaFlecha = 15 + (seleccion - 1) * 2;
        if (seleccion == enPagina + 1) filaFlecha = 23;
        ubicar(55, filaFlecha); cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "Lista doble     ENTER: elegir     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina + 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER) {
            if (seleccion == 0) { recientePrimero = !recientePrimero; pagina = 0; }
            else if (seleccion == enPagina + 1) formularioExperiencia(red, idSesion);
            else if (confirmarZona(24, "Eliminar este puesto?")) {
                if (red.eliminarExperiencia(idSesion, posiciones[seleccion - 1])) GestorArchivos::guardarTodo(red);
            }
        }
    }
}

// ---------- Historial de acciones (Pila) ----------

// Muestra la pila sin desapilar. ENTER deshace la accion del tope.
// Las flechas izquierda/derecha cambian el orden (la copia se invierte con Pila::invertir).
void seccionHistorialAcciones(RedProfesional& red, int idSesion) {
    bool masAntiguaPrimero = false;
    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "HISTORIAL DE ACCIONES (" << usuario->totalAcciones() << ")   Red: "
            << usuario->contarAcciones("Red") << "   Perfil: " << usuario->contarAcciones("Perfil");
        separador();
        ubicar(55, 13); cout << "Orden: " << (masAntiguaPrimero ? "mas antigua primero (pila invertida)" : "mas reciente primero (tope)");

        if (usuario->totalAcciones() == 0) {
            ubicar(58, 15); cout << "No hay acciones en esta sesion";
        }
        int i = 0;
        usuario->paraCadaAccion([&i](const Accion& a) {
            if (i < 8) {
                ubicar(58, 15 + i); cout << "[" << a.getCategoria() << "] " << recortar(a.getDescripcion(), 50);
            }
            i++;
            }, masAntiguaPrimero);

        ubicar(55, 24); cout << "Pila (LIFO): ENTER deshace la mas reciente";
        ubicar(55, 25); cout << TEXTO_GRIS << "<- ->: cambiar orden     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_IZQUIERDA || tecla == TECLA_DERECHA) masAntiguaPrimero = !masAntiguaPrimero;
        else if (tecla == TECLA_ENTER && usuario->totalAcciones() > 0) {
            limpiarZonaContenido();
            ubicarTitulo(); cout << "DESHACER" << COLOR_NORMAL;
            if (!confirmarZona(14, "Deshacer: " + recortar(usuario->ultimaAccion().getDescripcion(), 50))) continue;
            string descripcion;
            if (red.deshacerUltimaAccion(idSesion, descripcion)) GestorArchivos::guardarTodo(red);
        }
    }
}

// Menu interno de Mi perfil.
void seccionMiPerfil(RedProfesional& red, int idSesion) {
    int opcion = 0;
    const int totalOpciones = 4;
    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MI PERFIL";
        separador();
        ubicar(58, 14); cout << "Ver mis datos";
        ubicar(58, 16); cout << "Mis habilidades (" << usuario->totalHabilidades() << ")";
        ubicar(58, 18); cout << "Mi experiencia laboral (" << usuario->totalExperiencias() << ")";
        ubicar(58, 20); cout << "Historial de acciones (" << usuario->totalAcciones() << ")";
        ubicar(55, 14 + opcion * 2); cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "Lista, Lista doble y Pila     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
        else if (tecla == TECLA_ABAJO && opcion < totalOpciones - 1) opcion++;
        else if (tecla == TECLA_ENTER) {
            if (opcion == 0) mostrarPerfil(red, idSesion, "MI PERFIL");
            else if (opcion == 1) seccionHabilidades(red, idSesion);
            else if (opcion == 2) seccionExperiencia(red, idSesion);
            else if (opcion == 3) seccionHistorialAcciones(red, idSesion);
        }
    }
}

// ======================= Individuo: Mis certificaciones =======================

// Formulario en la zona de contenido. Al guardar (o con ESC) vuelve a la lista.
void formularioCertificacion(RedProfesional& red, int idSesion) {
    string nombre, institucion, fecha, codigo;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "AGREGAR CERTIFICACION";
        separador();
        ubicar(55, 13); cout << "Nombre:";
        ubicar(55, 15); cout << "Institucion:";
        ubicar(55, 17); cout << "Fecha (aaaa/mm/dd):";
        ubicar(55, 19); cout << "Codigo (opcional):";

        if (!leerCampoEn(76, 13, RedProfesional::MAX_CERTIFICACION, nombre)) return;
        if (!leerCampoEn(76, 15, RedProfesional::MAX_INSTITUCION, institucion)) return;
        if (!leerCampoEn(76, 17, 10, fecha)) return;
        if (!leerCampoEn(76, 19, RedProfesional::MAX_CODIGO, codigo)) return;

        if (red.agregarCertificacion(idSesion, nombre, institucion, fecha, codigo)) {
            GestorArchivos::guardarTodo(red);   // se guarda enseguida
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Lista de certificaciones en orden cronologico (MergeSort), 3 por pagina,
// y debajo la opcion Agregar certificacion.
//   <- ->  cambiar de pagina     ENTER  agregar     ESC  volver al menu
void seccionMisCertificaciones(RedProfesional& red, int idSesion) {
    int pagina = 0;
    while (true) {
        // Se ordena cada vez que se muestra, por si se acaba de agregar una.
        Lista<Certificacion> lista = red.certificacionesOrdenadas(idSesion);
        int total = (int)lista.longitud();
        int paginas = (total + 2) / 3;          // 3 certificaciones por pagina
        if (pagina >= paginas && paginas > 0) pagina = paginas - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS CERTIFICACIONES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separadorConOrden("MergeSort por fecha");

        if (total == 0) {
            ubicar(55, 13); cout << "Aun no tienes certificaciones";
        }

        // Cada certificacion ocupa 3 filas y deja 1 libre: filas 13, 17 y 21.
        int i = 0;
        for (Certificacion& c : lista) {
            if (i >= pagina * 3 && i < pagina * 3 + 3) {
                int y = 13 + (i - pagina * 3) * 4;
                ubicar(55, y);     cout << c.getNombre();
                ubicar(57, y + 1); cout << c.getInstitucion() << " - " << c.getFechaObtencion();
                ubicar(57, y + 2); cout << "Codigo: " << (c.getCodigoCredencial() == "" ? "-" : c.getCodigoCredencial());
            }
            i++;
        }

        ubicar(55, 25); cout << TEXTO_GRIS << "-> Agregar certificacion" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        if (tecla == TECLA_ENTER) formularioCertificacion(red, idSesion);
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) pagina--;
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) pagina++;
    }
}

// ======================= Individuo: Publicaciones =======================
// Todas las publicaciones de la red. Comentarios y me gusta se enlazan por ids.

// Escribe el texto de una publicacion en dos lineas.
// Si no cabe en una, corta en el ultimo espacio antes de la columna 60
// para no partir una palabra por la mitad.
void escribirTextoPublicacion(string texto, int x, int y) {
    if (texto.length() <= 60) {
        ubicar(x, y); cout << texto;
        return;
    }
    size_t corte = texto.rfind(' ', 60);
    if (corte == string::npos || corte == 0) corte = 60;
    ubicar(x, y);     cout << texto.substr(0, corte);
    ubicar(x, y + 1); cout << recortar(texto.substr(corte + (texto[corte] == ' ' ? 1 : 0)), 61);
}

void formularioPublicar(RedProfesional& red, int idSesion) {
    string linea1, linea2;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "NUEVA PUBLICACION";
        separador();
        ubicar(55, 14); cout << "Linea 1:";
        ubicar(55, 17); cout << "Linea 2 (opcional):";

        if (!leerCampoEn(55, 15, 60, linea1)) return;
        if (!leerCampoEn(55, 18, 60, linea2)) return;

        string texto = linea1;
        if (linea2 != "") texto = texto + " " + linea2;

        if (red.publicar(idSesion, texto) != -1) {
            GestorArchivos::guardarTodo(red);
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Comentario nuevo (idPadre = 0) o respuesta a un comentario (idPadre = su id).
void formularioComentario(RedProfesional& red, int idSesion, int idPublicacion, int idPadre, string titulo) {
    string texto;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << recortar(titulo, 64);
        separador();
        ubicar(55, 14); cout << "Comentario:";

        if (!leerCampoEn(55, 15, RedProfesional::MAX_COMENTARIO, texto)) return;

        if (red.comentar(idSesion, idPublicacion, texto, idPadre) != -1) {
            GestorArchivos::guardarTodo(red);
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Detalle de una publicacion: me gusta, comentar y el hilo de comentarios.
// Opciones: 0 = Me gusta / Quitar me gusta, 1 = Comentar,
//           2 en adelante = comentarios de la pagina (ENTER responde a ese comentario).
void verPublicacion(RedProfesional& red, int idSesion, int idPublicacion) {
    int seleccion = 0;
    int pagina = 0;
    while (true) {
        const Publicacion* p = red.obtenerPublicacion(idPublicacion);
        if (p == nullptr) return;

        // El hilo se arma con la funcion recursiva y se guarda en dos listas:
        // el texto de cada linea (con sangria segun el nivel) y el id del comentario.
        Lista<string> lineas;
        Lista<int> ids;
        red.paraCadaComentarioEnHilo(idPublicacion, [&](const Comentario& c, int nivel) {
            string linea = string(nivel * 3, ' ');
            if (nivel > 0) linea = linea + "|_ ";
            linea = linea + red.nombreDe(c.getIdAutor()) + ": " + c.getTexto();
            lineas.agregaFinal(recortar(linea, 61));
            ids.agregaFinal(c.getId());
            });

        int total = (int)lineas.longitud();
        int paginas = (total + 5) / 6;          // 6 comentarios por pagina
        if (pagina >= paginas && paginas > 0) pagina = paginas - 1;
        int enPagina = total - pagina * 6;
        if (enPagina > 6) enPagina = 6;
        if (seleccion > 1 + enPagina) seleccion = 1 + enPagina;

        limpiarZonaContenido();
        ubicarTitulo(); cout << recortar(red.nombreDe(p->getIdAutor()) + " - " + p->getFecha(), 64);
        separador();
        escribirTextoPublicacion(p->getTexto(), 55, 13);
        ubicar(55, 15); cout << p->getMeGusta() << " me gusta     " << total << " comentarios";

        ubicar(58, 17); cout << (p->leGustaA(idSesion) ? "Quitar me gusta" : "Me gusta");
        ubicar(58, 18); cout << "Comentar";

        ubicar(55, 19); cout << "COMENTARIOS";
        if (paginas > 1) cout << "   Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";

        // Comentarios de la pagina actual en las filas 20 a 25.
        int i = 0;
        for (string& linea : lineas) {
            if (i >= pagina * 6 && i < pagina * 6 + 6) {
                ubicar(58, 20 + (i - pagina * 6)); cout << linea;
            }
            i++;
        }

        // Flecha: opciones 0 y 1 en las filas 17 y 18; comentarios desde la fila 20.
        int filaFlecha = (seleccion < 2) ? 17 + seleccion : 20 + (seleccion - 2);
        ubicar(55, filaFlecha); cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < 1 + enPagina) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 1; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 1; }
        else if (tecla == TECLA_ENTER) {
            if (seleccion == 0) {
                if (p->leGustaA(idSesion)) red.quitarMeGusta(idSesion, idPublicacion);
                else red.darMeGusta(idSesion, idPublicacion);
                GestorArchivos::guardarTodo(red);
            }
            else if (seleccion == 1) {
                formularioComentario(red, idSesion, idPublicacion, 0, "COMENTAR");
            }
            else {
                int posicion = pagina * 6 + (seleccion - 2);
                int idComentario = ids.obtenerPos(posicion);
                formularioComentario(red, idSesion, idPublicacion, idComentario,
                    "RESPONDER A: " + lineas.obtenerPos(posicion));
            }
        }
    }
}

// Feed de publicaciones. Con soloMias = true muestra solo las del usuario
// (seccion "Mis publicaciones"); con false, todas las de la red.
// Opciones: 0 = Nueva publicacion, 1 = Ordenar por (fecha / popularidad),
//           2 y 3 = las publicaciones de la pagina (ENTER abre el detalle).
void seccionPublicaciones(RedProfesional& red, int idSesion, bool soloMias) {
    bool porPopularidad = false;
    int seleccion = 0;
    int pagina = 0;
    while (true) {
        // MergeSort en cada vuelta: asi aparecen los cambios (nuevas, me gusta...).
        Lista<Publicacion> ordenadas;
        if (porPopularidad) ordenadas = red.feedPorPopularidad();
        else ordenadas = red.feedPorFecha();

        // En "Mis publicaciones" se quedan solo las del usuario (ya ordenadas).
        Lista<Publicacion> feed;
        for (Publicacion& p : ordenadas) {
            if (!soloMias || p.esDeAutor(idSesion)) feed.agregaFinal(p);
        }

        int total = (int)feed.longitud();
        int paginas = (total + 1) / 2;          // 2 publicaciones por pagina
        if (pagina >= paginas && paginas > 0) pagina = paginas - 1;
        int enPagina = total - pagina * 2;
        if (enPagina > 2) enPagina = 2;
        if (seleccion > 1 + enPagina) seleccion = 1 + enPagina;

        limpiarZonaContenido();
        ubicarTitulo(); cout << (soloMias ? "MIS PUBLICACIONES (" : "PUBLICACIONES (") << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separadorConOrden(porPopularidad ? "MergeSort por me gusta" : "MergeSort por fecha");
        ubicar(58, 13); cout << "Nueva publicacion";
        ubicar(58, 14); cout << "Ordenar por: " << (porPopularidad ? "popularidad" : "fecha");

        if (total == 0) {
            ubicar(58, 16); cout << (soloMias ? "Aun no has publicado nada" : "Aun no hay publicaciones");
        }

        // Cada publicacion ocupa 4 filas: autor y fecha, texto (2 lineas) y contadores.
        int idsPagina[2] = { 0, 0 };
        int i = 0;
        for (Publicacion& p : feed) {
            if (i >= pagina * 2 && i < pagina * 2 + 2) {
                int posicion = i - pagina * 2;
                int y = 16 + posicion * 5;
                idsPagina[posicion] = p.getId();
                ubicar(58, y); cout << recortar(red.nombreDe(p.getIdAutor()) + " - " + p.getFecha(), 61);
                escribirTextoPublicacion(p.getTexto(), 58, y + 1);
                ubicar(58, y + 3); cout << p.getMeGusta() << " me gusta     "
                    << red.contarComentarios(p.getId()) << " comentarios";
            }
            i++;
        }

        // Flecha: opciones 0 y 1 en las filas 13 y 14; publicaciones en las filas 16 y 21.
        int filaFlecha = (seleccion < 2) ? 13 + seleccion : 16 + (seleccion - 2) * 5;
        ubicar(55, filaFlecha); cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < 1 + enPagina) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) pagina--;
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) pagina++;
        else if (tecla == TECLA_ENTER) {
            if (seleccion == 0) formularioPublicar(red, idSesion);
            else if (seleccion == 1) { porPopularidad = !porPopularidad; pagina = 0; }
            else verPublicacion(red, idSesion, idsPagina[seleccion - 2]);
        }
    }
}


// ======================= Individuo: Empleos y postulaciones =======================

// Busca la postulacion del usuario para una vacante concreta.
// Devuelve nullptr cuando aun no ha postulado.
const Postulacion* obtenerPostulacionUsuarioVacante(RedProfesional& red, int idUsuario, int idVacante) {
    const Postulacion* encontrada = nullptr;
    red.paraCadaPostulacionDe(idUsuario, [&encontrada, idVacante](const Postulacion& p) {
        if (p.esDeVacante(idVacante)) encontrada = &p;
        });
    return encontrada;
}

// Km con un decimal a partir de metros: 8460 -> "8.5 km". Si es -1: "? km".
string textoKm(int metros) {
    if (metros < 0) return "? km";
    int decimas = (metros + 50) / 100;
    return std::to_string(decimas / 10) + "." + std::to_string(decimas % 10) + " km";
}

// Por debajo de este porcentaje se avisa que la compatibilidad es baja.
const int COMPATIBILIDAD_MINIMA = 50;

// Detalle de una oferta para el usuario. Si la vacante esta activa y todavia
// no postulo, ENTER permite confirmar la postulacion. Si la compatibilidad es
// baja se avisa, pero se puede postular de todas formas.
void detalleEmpleoUsuario(RedProfesional& red, int idSesion, int idVacante) {
    while (true) {
        const Vacante* vacante = red.obtenerVacante(idVacante);
        if (vacante == nullptr) return;

        const Postulacion* postulacion = obtenerPostulacionUsuarioVacante(red, idSesion, idVacante);
        int compatibilidad = red.calcularCompatibilidad(idSesion, idVacante);

        limpiarZonaContenido();
        ubicarTitulo(); cout << recortar(vacante->getTitulo(), 63);
        separador();
        ubicar(55, 13); cout << "Empresa: " << recortar(red.nombreEmpresa(vacante->getIdEmpresa()), 54);
        ubicar(55, 14); cout << "Modalidad: " << valorOVacio(vacante->getModalidad());
        ubicar(55, 15); cout << "Compatibilidad: " << compatibilidad << "%";
        if (compatibilidad < COMPATIBILIDAD_MINIMA) cout << TEXTO_AMBAR << "  (baja)" << COLOR_NORMAL;
        ubicar(55, 16); cout << "Vacante: " << (vacante->estaActiva() ? "Activa" : "Cerrada");

        int metros;
        Lista<int> ruta = red.rutaHastaVacante(idSesion, idVacante, metros);
        if (!ruta.esVacia()) {
            string textoRuta = "";
            ruta.paraCada([&](const int& d) {
                if (textoRuta != "") textoRuta += " -> ";
                textoRuta += red.nombreDistrito(d);
                });
            ubicar(55, 17); cout << recortar("Ruta: " + textoRuta + " (" + textoKm(metros) + ")", 63);
        }

        ubicar(55, 18); cout << "Descripcion:";
        escribirTextoPublicacion(recortar(valorOVacio(vacante->getDescripcion()), 118), 57, 19);
        ubicar(55, 21); cout << "Requisitos: " << recortar(valorOVacio(vacante->getRequisitos()), 51);

        if (postulacion != nullptr) {
            ubicar(55, 23); cout << "Postulacion: " << postulacion->estadoToString()
                << "     Fecha: " << postulacion->getFecha();
            ubicar(55, 24); cout << "ESC: volver";

            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        if (!vacante->estaActiva()) {
            ubicar(55, 23); cout << "Esta vacante ya no recibe postulaciones";
            ubicar(55, 24); cout << "ESC: volver";
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        ubicar(55, 23); cout << "-> Postular a esta vacante";
        ubicar(55, 24); cout << "ENTER: postular     ESC: volver";

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        if (tecla != TECLA_ENTER) continue;

        limpiarZonaContenido();
        ubicar(55, 14); cout << "CONFIRMAR POSTULACION";
        ubicar(55, 16); cout << recortar(vacante->getTitulo(), 60);
        ubicar(55, 17); cout << recortar(red.nombreEmpresa(vacante->getIdEmpresa()), 60);
        if (compatibilidad < COMPATIBILIDAD_MINIMA) {
            ubicar(55, 19); cout << TEXTO_AMBAR << "Tu compatibilidad con esta vacante es de " << compatibilidad << "%" << COLOR_NORMAL;
            ubicar(55, 20); cout << recortar("Te falta: " + red.requisitosFaltantes(idSesion, idVacante), 63);
            ubicar(55, 21); cout << "Puedes postular, pero la empresa podria no aceptarte.";
            ubicar(55, 23); cout << "ENTER: postular de todas formas     ESC: cancelar";
        }
        else {
            ubicar(55, 20); cout << "ENTER: confirmar     ESC: cancelar";
        }

        int confirmar = leerTecla();
        if (confirmar == TECLA_ESC) continue;
        if (confirmar != TECLA_ENTER) continue;

        if (red.postular(idSesion, idVacante) != -1) {
            GestorArchivos::guardarTodo(red);
            limpiarZonaContenido();
            ubicar(55, 15); cout << "Postulacion realizada correctamente";
            ubicar(55, 17); cout << "ENTER: continuar";
            while (leerTecla() != TECLA_ENTER) {}
        }
        else {
            if (!mostrarErrorZona(red.getUltimoError())) return;
        }
    }
}

// Lista las vacantes activas. ENTER abre el detalle y permite postular.
// Se muestran 4 ofertas por pagina. La tecla O pasa al siguiente orden:
//   0 zona:  tu distrito y los que colindan; si no hay, hasta 2 distritos (BFS)
//   1 km:    de la mas cercana a la mas lejana (Dijkstra + ShellSort)
//   2 fecha: de la mas reciente a la mas antigua (MergeSort)
void seccionEmpleos(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;
    int orden = 0;
    string nombreOrden[3] = { "Grafo: tu distrito y los que colindan",
        "Dijkstra + ShellSort por km a tu distrito", "MergeSort por fecha de publicacion" };
    string siguienteOrden[3] = { "por km", "por fecha", "tu zona" };

    while (true) {
        Lista<Vacante> disponibles;
        bool ampliada = false;
        if (orden == 0) {
            disponibles = red.vacantesCercanas(idSesion);
            if (disponibles.esVacia()) {
                disponibles = red.vacantesZonaAmpliada(idSesion, 2);
                ampliada = true;
            }
        }
        else if (orden == 1) disponibles = red.vacantesPorDistancia(idSesion);
        else disponibles = red.vacantesPorFecha();

        int total = (int)disponibles.longitud();
        int paginas = (total + 3) / 4;
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "EMPLEOS DISPONIBLES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        if (ampliada) separadorConOrden("BFS: hasta 2 distritos de distancia");
        else separadorConOrden(nombreOrden[orden]);
        if (ampliada && total > 0) {
            ubicar(55, 13); cout << TEXTO_GRIS << "Sin vacantes en tu zona: se muestran las de hasta 2 distritos" << COLOR_NORMAL;
        }

        if (total == 0) {
            ubicar(55, 14);
            if (orden == 0) cout << "No hay vacantes en tu zona ni a 2 distritos";
            else cout << "No hay vacantes activas por el momento";
            ubicar(55, 16); cout << "ESC: volver";
        }

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (Vacante& v : disponibles) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = v.getId();

                const Postulacion* p = obtenerPostulacionUsuarioVacante(red, idSesion, v.getId());
                ubicar(58, y); cout << recortar(v.getTitulo(), 43);
                if (p != nullptr) cout << "  " << estadoConColor(p->estadoToString());
                ubicar(104, y);
                if (orden == 1) {
                    int metros;
                    red.rutaHastaVacante(idSesion, v.getId(), metros);
                    cout << textoKm(metros);
                }
                else {
                    const Empresa* empresa = red.obtenerEmpresa(v.getIdEmpresa());
                    cout << recortar(empresa != nullptr ? valorOVacio(empresa->getUbicacion()) : string("-"), 16);
                }
                ubicar(58, y + 1); cout << recortar(red.nombreEmpresa(v.getIdEmpresa())
                    + " - " + valorOVacio(v.getModalidad()), 42);
                ubicar(104, y + 1); cout << barraPintada(red.calcularCompatibilidad(idSesion, v.getId()));
            }
            i++;
        }

        if (enPagina > 0) {
            ubicar(55, 14 + seleccion * 3); cout << flechaSeleccion();
        }
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: ver   O: " << siguienteOrden[orden] << "   ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == 'o' || tecla == 'O') { orden = (orden + 1) % 3; pagina = 0; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            detalleEmpleoUsuario(red, idSesion, idsPagina[seleccion]);
    }
}

// Historial de postulaciones del usuario. Muestra el puesto, empresa,
// fecha y estado actual. ENTER abre nuevamente el detalle de la vacante.
void seccionMisPostulaciones(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        Lista<Postulacion> mias;
        red.paraCadaPostulacionDe(idSesion, [&mias](const Postulacion& p) {
            mias.agregaFinal(p);
            });

        int total = (int)mias.longitud();
        int paginas = (total + 3) / 4;
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS POSTULACIONES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separador();

        if (total == 0) {
            ubicar(55, 14); cout << "Aun no has postulado a ninguna vacante";
            ubicar(55, 16); cout << "Puedes hacerlo desde la seccion Empleos";
        }

        int idsVacante[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (Postulacion& p : mias) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                const Vacante* v = red.obtenerVacante(p.getIdVacante());
                idsVacante[pos] = p.getIdVacante();

                string titulo = (v != nullptr ? v->getTitulo() : string("Vacante no disponible"));
                string empresa = (v != nullptr ? red.nombreEmpresa(v->getIdEmpresa()) : string("Empresa no disponible"));

                ubicar(58, y); cout << recortar(titulo, 42) << "  " << estadoConColor(p.estadoToString());
                ubicar(58, y + 1); cout << recortar(empresa + " - Postulo: " + p.getFecha(), 58);
            }
            i++;
        }

        if (enPagina > 0) {
            ubicar(55, 14 + seleccion * 3); cout << flechaSeleccion();
        }

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0 && idsVacante[seleccion] != 0)
            detalleEmpleoUsuario(red, idSesion, idsVacante[seleccion]);
    }
}

// ======================= Individuo: Recomendaciones =======================

void avisoRecomendaciones(string mensaje) {
    limpiarZonaContenido();
    ubicar(55, 15); cout << mensaje;
    ubicar(55, 18); cout << "ENTER: continuar     ESC: volver";
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESC) return;
    }
}

// Muestra una recomendacion completa. Solo se abre desde las listas recibidas
// o enviadas del usuario que tiene la sesion activa.
void detalleRecomendacion(RedProfesional& red, int idSesion, int idRecomendacion) {
    const Recomendacion* r = red.obtenerRecomendacion(idRecomendacion);
    if (r == nullptr) return;
    if (r->getIdEmisor() != idSesion && r->getIdReceptor() != idSesion) return;

    limpiarZonaContenido();
    ubicarTitulo(); cout << "DETALLE DE RECOMENDACION";
    separador();
    ubicar(55, 14); cout << "De:   " << recortar(red.nombreDe(r->getIdEmisor()), 55);
    ubicar(55, 15); cout << "Para: " << recortar(red.nombreDe(r->getIdReceptor()), 55);
    ubicar(55, 16); cout << "Fecha: " << r->getFecha();
    ubicar(55, 18); cout << "Recomendacion:";
    escribirTextoPublicacion(r->getTexto(), 55, 19);
    ubicar(55, 23); cout << "ESC: volver";

    while (leerTecla() != TECLA_ESC) {}
}

// Recibidas o enviadas, ordenadas por fecha descendente desde RedProfesional.
// Se muestran tres por pagina y ENTER abre el texto completo.
void listaRecomendaciones(RedProfesional& red, int idSesion, bool recibidas) {
    int pagina = 0;
    int seleccion = 0;
    const int porPagina = 3;

    while (true) {
        Lista<Recomendacion> lista = recibidas
            ? red.recomendacionesRecibidas(idSesion)
            : red.recomendacionesEnviadas(idSesion);

        int total = (int)lista.longitud();
        int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;
        if (pagina >= paginas) pagina = paginas - 1;
        if (pagina < 0) pagina = 0;

        int inicio = pagina * porPagina;
        int enPagina = total - inicio;
        if (enPagina > porPagina) enPagina = porPagina;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << (recibidas ? "RECOMENDACIONES RECIBIDAS (" : "RECOMENDACIONES ENVIADAS (") << total << ")";
        if (paginas > 1) cout << "  Pag. " << pagina + 1 << "/" << paginas;
        separadorConOrden("MergeSort por fecha");

        if (total == 0) {
            ubicar(55, 15); cout << (recibidas ? "Aun no has recibido recomendaciones" : "Aun no has escrito recomendaciones");
        }

        int idsPagina[3] = { 0, 0, 0 };
        for (int i = 0; i < enPagina; i++) {
            const Recomendacion& r = lista.obtenerPos(inicio + i);
            idsPagina[i] = r.getId();
            int y = 14 + i * 4;
            string persona = recibidas ? red.nombreDe(r.getIdEmisor()) : red.nombreDe(r.getIdReceptor());
            ubicar(58, y); cout << (recibidas ? "De: " : "Para: ") << recortar(persona, 48);
            ubicar(58, y + 1); cout << recortar(r.getTexto(), 57);
            ubicar(58, y + 2); cout << r.getFecha();
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 4), cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: ver detalle   <- -> pagina   ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            detalleRecomendacion(red, idSesion, idsPagina[seleccion]);
    }
}

// Formulario de dos lineas, igual que una publicacion, para no desbordar la
// consola. RedProfesional valida otra vez la relacion y la longitud.
void formularioRecomendacion(RedProfesional& red, int idSesion, int idContacto) {
    const Usuario* contacto = red.buscarUsuario(idContacto);
    if (contacto == nullptr) return;

    while (true) {
        string linea1, linea2;
        limpiarZonaContenido();
        ubicarTitulo(); cout << "ESCRIBIR RECOMENDACION";
        separador();
        ubicar(55, 13); cout << "Para: " << recortar(contacto->getNombreCompleto(), 55);
        ubicar(55, 15); cout << "Linea 1:";
        ubicar(55, 18); cout << "Linea 2 (opcional):";

        if (!leerCampoEn(55, 16, 60, linea1)) return;
        if (!leerCampoEn(55, 19, 60, linea2)) return;

        string texto = linea1;
        if (linea2 != "") texto = texto + " " + linea2;

        limpiarZonaContenido();
        ubicar(55, 14); cout << "Enviar recomendacion a " << recortar(contacto->getNombreCompleto(), 36) << "?";
        ubicar(55, 17); escribirTextoPublicacion(texto, 55, 17);
        ubicar(55, 21); cout << "ENTER: confirmar     ESC: cancelar";
        if (leerTecla() != TECLA_ENTER) return;

        if (red.recomendar(idSesion, idContacto, texto) != -1) {
            GestorArchivos::guardarTodo(red);
            avisoRecomendaciones("Recomendacion enviada correctamente");
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Seleccion de un contacto directo. Se reutiliza la lista alfabetica que ya
// usa QuickSort en el modulo Mi red.
void seleccionarContactoParaRecomendar(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;
    const int porPagina = 4;

    while (true) {
        Lista<int> contactos = red.contactosOrdenadosPorNombre(idSesion);
        int total = (int)contactos.longitud();
        int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;
        if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * porPagina;
        int enPagina = total - inicio;
        if (enPagina > porPagina) enPagina = porPagina;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "ELEGIR CONTACTO PARA RECOMENDAR";
        separadorConOrden("QuickSort por nombre");

        if (total == 0) {
            ubicar(55, 15); cout << "Necesitas al menos un contacto para recomendarlo";
            ubicar(55, 17); cout << "Puedes agregar contactos desde Mi red";
        }

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (int& idContacto : contactos) {
            if (i >= inicio && i < inicio + porPagina) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = idContacto;
                const Usuario* u = red.buscarUsuario(idContacto);
                if (u != nullptr) {
                    ubicar(58, y); cout << recortar(u->getNombreCompleto(), 55);
                    ubicar(58, y + 1); cout << recortar(valorOVacio(u->getTitular()), 55);
                }
            }
            i++;
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 3), cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: seleccionar   <- -> pagina   ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0) {
            formularioRecomendacion(red, idSesion, idsPagina[seleccion]);
            return;
        }
    }
}

// Menu del modulo. Las recomendaciones recibidas y enviadas se conservan como
// historial; escribir una nueva solo esta permitido para contactos directos.
void seccionRecomendaciones(RedProfesional& red, int idSesion) {
    int opcion = 0;
    const int totalOpciones = 3;

    while (true) {
        Lista<Recomendacion> recibidas = red.recomendacionesRecibidas(idSesion);
        Lista<Recomendacion> enviadas = red.recomendacionesEnviadas(idSesion);

        limpiarZonaContenido();
        ubicarTitulo(); cout << "RECOMENDACIONES";
        separador();
        ubicar(58, 14); cout << "Recibidas (" << recibidas.longitud() << ")";
        ubicar(58, 16); cout << "Enviadas (" << enviadas.longitud() << ")";
        ubicar(58, 18); cout << "Escribir recomendacion";
        ubicar(55, 14 + opcion * 2); cout << flechaSeleccion();
        ubicar(55, 22); cout << "Solo puedes recomendar a contactos directos";
        ubicar(55, 25); cout << TEXTO_GRIS << "Flechas: moverse   ENTER: abrir   ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
        else if (tecla == TECLA_ABAJO && opcion < totalOpciones - 1) opcion++;
        else if (tecla == TECLA_ENTER) {
            if (opcion == 0) listaRecomendaciones(red, idSesion, true);
            else if (opcion == 1) listaRecomendaciones(red, idSesion, false);
            else seleccionarContactoParaRecomendar(red, idSesion);
        }
    }
}

// ======================= Individuo: Mi red =======================

// Muestra un aviso corto dentro del panel derecho y espera ENTER o ESC.
void avisoRed(string mensaje) {
    limpiarZonaContenido();
    ubicar(55, 15); cout << mensaje;
    ubicar(55, 18); cout << "ENTER: continuar     ESC: volver";
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESC) return;
    }
}

// Formulario sencillo para enviar una solicitud de conexion.
void formularioSolicitudConexion(RedProfesional& red, int idSesion, int idDestino) {
    const Usuario* destino = red.buscarUsuario(idDestino);
    if (destino == nullptr) return;

    while (true) {
        string mensaje;
        limpiarZonaContenido();
        ubicarTitulo(); cout << "ENVIAR SOLICITUD DE CONEXION";
        separador();
        ubicar(55, 14); cout << "A: " << recortar(destino->getNombreCompleto(), 57);
        ubicar(55, 15); cout << recortar(valorOVacio(destino->getTitular()), 60);
        ubicar(55, 17); cout << "Mensaje (opcional, max. 55):";
        ubicar(55, 20); cout << "ENTER: enviar     ESC: cancelar";

        if (!leerCampoEn(55, 18, 55, mensaje)) return;
        if (mensaje == "") mensaje = "Me gustaria conectar contigo";

        if (red.enviarSolicitud(idSesion, idDestino, mensaje)) {
            GestorArchivos::guardarTodo(red);
            avisoRed("Solicitud enviada correctamente a " + recortar(destino->getNombreCompleto(), 36));
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Ficha de una persona dentro de Mi red. Desde aqui se puede enviar una
// solicitud o eliminar el contacto existente.
void detallePersonaRed(RedProfesional& red, int idSesion, int idPersona) {
    while (true) {
        const Usuario* persona = red.buscarUsuario(idPersona);
        if (persona == nullptr) return;

        bool contacto = red.sonContactos(idSesion, idPersona);
        bool pendiente = red.existeSolicitudPendienteEntre(idSesion, idPersona);

        limpiarZonaContenido();
        ubicarTitulo(); cout << "PERFIL DE RED";
        separador();
        ubicar(55, 14); cout << "Nombre:";       ubicar(68, 14); cout << recortar(persona->getNombreCompleto(), 48);
        ubicar(55, 15); cout << "Titular:";      ubicar(68, 15); cout << recortar(valorOVacio(persona->getTitular()), 48);
        ubicar(55, 16); cout << "Distrito:";     ubicar(68, 16); cout << recortar(valorOVacio(persona->getUbicacion()), 48);
        ubicar(55, 17); cout << "ID:";           ubicar(68, 17); cout << persona->getId();
        ubicar(55, 19); cout << "Relacion:";
        ubicar(68, 19);
        if (contacto) cout << "Contacto directo";
        else if (pendiente) cout << "Solicitud pendiente";
        else cout << "Sin conexion";

        if (contacto) {
            ubicar(55, 22); cout << "-> Eliminar de mis contactos";
            ubicar(55, 24); cout << "ENTER: eliminar     ESC: volver";
        }
        else if (!pendiente) {
            ubicar(55, 22); cout << "-> Enviar solicitud de conexion";
            ubicar(55, 24); cout << "ENTER: conectar     ESC: volver";
        }
        else {
            ubicar(55, 22); cout << "Ya existe una solicitud pendiente entre ambos";
            ubicar(55, 24); cout << "ESC: volver";
        }

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        if (tecla != TECLA_ENTER) continue;

        if (!contacto && pendiente) continue;
        if (!contacto) {
            formularioSolicitudConexion(red, idSesion, idPersona);
            continue;
        }

        limpiarZonaContenido();
        ubicar(55, 15); cout << "Eliminar a " << recortar(persona->getNombreCompleto(), 43) << " de tus contactos?";
        ubicar(55, 18); cout << "ENTER: confirmar     ESC: cancelar";
        int confirmar = leerTecla();
        if (confirmar != TECLA_ENTER) continue;

        if (red.eliminarContacto(idSesion, idPersona)) {
            GestorArchivos::guardarTodo(red);
            avisoRed("Contacto eliminado correctamente");
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Contactos directos. La lista viene ordenada alfabeticamente mediante
// QuickSort desde RedProfesional::contactosOrdenadosPorNombre.
void seccionContactosRed(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        Lista<int> contactos = red.contactosOrdenadosPorNombre(idSesion);
        int total = (int)contactos.longitud();
        int paginas = (total + 3) / 4;
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS CONTACTOS (" << total << ")";
        if (paginas > 1) cout << "  Pagina " << pagina + 1 << " de " << paginas << " (<- ->)";
        separadorConOrden("QuickSort por nombre");

        if (total == 0) {
            ubicar(55, 14); cout << "Aun no tienes contactos";
            ubicar(55, 16); cout << "Busca personas o revisa las sugerencias de conexion";
        }

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (int& idContacto : contactos) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = idContacto;
                const Usuario* u = red.buscarUsuario(idContacto);
                if (u != nullptr) {
                    ubicar(58, y); cout << recortar(u->getNombreCompleto(), 55);
                    ubicar(58, y + 1); cout << recortar(valorOVacio(u->getTitular()), 55);
                }
            }
            i++;
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 3), cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            detallePersonaRed(red, idSesion, idsPagina[seleccion]);
    }
}

// Las solicitudes se atienden en el mismo orden en que llegaron porque
// Usuario las guarda en una Cola. Se muestra la solicitud mas antigua.
void seccionSolicitudesRed(RedProfesional& red, int idSesion) {
    int seleccion = 0; // 0 aceptar, 1 rechazar

    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "SOLICITUDES RECIBIDAS (" << usuario->cantidadSolicitudesPendientes() << ")";
        separador();

        if (!usuario->tieneSolicitudesPendientes()) {
            ubicar(55, 15); cout << "No tienes solicitudes pendientes";
            ubicar(55, 18); cout << "ESC: volver";
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        const SolicitudConexion& solicitud = usuario->verSiguienteSolicitud();
        const Usuario* emisor = red.buscarUsuario(solicitud.getIdEmisor());
        string nombre = (emisor != nullptr ? emisor->getNombreCompleto() : string("Usuario no disponible"));

        ubicar(55, 14); cout << "De: " << recortar(nombre, 58);
        ubicar(55, 15); cout << "Fecha: " << solicitud.getFecha();
        ubicar(55, 17); cout << "Mensaje:";
        ubicar(57, 18); cout << recortar(valorOVacio(solicitud.getMensaje()), 58);
        ubicar(58, 21); cout << "Aceptar solicitud";
        ubicar(58, 22); cout << "Rechazar solicitud";
        ubicar(55, 21 + seleccion); cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA) seleccion = 0;
        else if (tecla == TECLA_ABAJO) seleccion = 1;
        else if (tecla == TECLA_ENTER) {
            bool aceptar = seleccion == 0;
            if (red.responderSiguienteSolicitud(idSesion, aceptar)) {
                GestorArchivos::guardarTodo(red);
                avisoRed(aceptar ? "Solicitud aceptada. Ahora son contactos." : "Solicitud rechazada.");
            }
            else if (!mostrarErrorZona(red.getUltimoError())) return;
        }
    }
}

// Busca usuarios por nombre o titular. Los resultados tambien se entregan
// ordenados con QuickSort para mantener una presentacion alfabetica.
void seccionBuscarPersonasRed(RedProfesional& red, int idSesion) {
    string consulta;
    limpiarZonaContenido();
    ubicarTitulo(); cout << "BUSCAR PERSONAS";
    separador();
    ubicar(55, 14); cout << "Nombre o titular:";
    ubicar(55, 17); cout << "ENTER: buscar     ESC: volver";
    if (!leerCampoEn(74, 14, 35, consulta)) return;

    Lista<int> resultados = red.buscarPersonas(idSesion, consulta);
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        int total = (int)resultados.longitud();
        int paginas = (total + 3) / 4;
        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "RESULTADOS PARA: " << recortar(consulta, 30) << " (" << total << ")";
        if (paginas > 1) cout << "  Pag. " << pagina + 1 << "/" << paginas;
        separadorConOrden("QuickSort por nombre");

        if (total == 0) ubicar(55, 15), cout << "No se encontraron personas";

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (int& idPersona : resultados) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = idPersona;
                const Usuario* u = red.buscarUsuario(idPersona);
                if (u != nullptr) {
                    string estado = red.sonContactos(idSesion, idPersona) ? " [Contacto]" :
                        (red.existeSolicitudPendienteEntre(idSesion, idPersona) ? " [Pendiente]" : "");
                    ubicar(58, y); cout << recortar(u->getNombreCompleto() + estado, 58);
                    ubicar(58, y + 1); cout << recortar(valorOVacio(u->getTitular()), 58);
                }
            }
            i++;
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 3), cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            detallePersonaRed(red, idSesion, idsPagina[seleccion]);
    }
}

// Personas de segundo grado. RedProfesional las obtiene con un recorrido
// recursivo con control de visitados y luego las ordena con QuickSort:
// mas contactos en comun primero y, en empate, alfabeticamente.
void seccionSugerenciasRed(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        Lista<SugerenciaConexion> sugerencias = red.sugerenciasConexion(idSesion);
        int total = (int)sugerencias.longitud();
        int paginas = (total + 3) / 4;
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "SUGERENCIAS DE CONEXION (" << total << ")";
        if (paginas > 1) cout << "  Pag. " << pagina + 1 << "/" << paginas;
        separadorConOrden("QuickSort por contactos en comun");

        if (total == 0) {
            ubicar(55, 14); cout << "No hay sugerencias nuevas por ahora";
            ubicar(55, 16); cout << "Las sugerencias se basan en contactos en comun";
        }

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (SugerenciaConexion& sug : sugerencias) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = sug.idUsuario;
                const Usuario* u = red.buscarUsuario(sug.idUsuario);
                if (u != nullptr) {
                    ubicar(58, y); cout << recortar(u->getNombreCompleto(), 40);
                    ubicar(101, y); cout << sug.contactosEnComun << " en comun";
                    ubicar(58, y + 1); cout << recortar(valorOVacio(u->getTitular()), 58);
                }
            }
            i++;
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 3), cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            detallePersonaRed(red, idSesion, idsPagina[seleccion]);
    }
}

void deshacerAccionRed(RedProfesional& red, int idSesion) {
    limpiarZonaContenido();
    ubicar(55, 14); cout << "DESHACER ULTIMA ACCION DE RED";
    ubicar(55, 16); cout << "Revierte la ultima accion de la pila (red o perfil).";
    ubicar(55, 19); cout << "ENTER: confirmar     ESC: cancelar";
    if (leerTecla() != TECLA_ENTER) return;

    string descripcion;
    if (red.deshacerUltimaAccion(idSesion, descripcion)) {
        GestorArchivos::guardarTodo(red);
        avisoRed("Deshecho: " + recortar(descripcion, 48));
    }
    else {
        mostrarErrorZona(red.getUltimoError());
    }
}

// Menu interno de Mi red. Mantiene juntas las operaciones relacionadas con
// conexiones y deja visible el uso de QuickSort en contactos y sugerencias.
void seccionMiRed(RedProfesional& red, int idSesion) {
    int opcion = 0;
    const int totalOpciones = 5;

    while (true) {
        const Usuario* usuario = red.buscarUsuario(idSesion);
        if (usuario == nullptr) return;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MI RED";
        separador();
        ubicar(58, 14); cout << "Mis contactos (" << usuario->totalContactos() << ")";
        ubicar(58, 16); cout << "Solicitudes recibidas (" << usuario->cantidadSolicitudesPendientes() << ")";
        ubicar(58, 18); cout << "Buscar personas";
        ubicar(58, 20); cout << "Sugerencias para ti";
        ubicar(58, 22); cout << "Deshacer ultima accion";
        ubicar(55, 14 + opcion * 2); cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "QuickSort: contactos y sugerencias     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
        else if (tecla == TECLA_ABAJO && opcion < totalOpciones - 1) opcion++;
        else if (tecla == TECLA_ENTER) {
            if (opcion == 0) seccionContactosRed(red, idSesion);
            else if (opcion == 1) seccionSolicitudesRed(red, idSesion);
            else if (opcion == 2) seccionBuscarPersonasRed(red, idSesion);
            else if (opcion == 3) seccionSugerenciasRed(red, idSesion);
            else if (opcion == 4) deshacerAccionRed(red, idSesion);
        }
    }
}

// ======================= Individuo: Mensajes =======================

void avisoMensajes(string mensaje) {
    limpiarZonaContenido();
    ubicar(55, 15); cout << mensaje;
    ubicar(55, 18); cout << "ENTER: continuar     ESC: volver";
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESC) return;
    }
}

// Formulario de una sola linea para enviar un mensaje a un contacto.
// RedProfesional vuelve a validar que ambos sean contactos antes de guardarlo.
void formularioNuevoMensaje(RedProfesional& red, int idSesion, int idContacto) {
    const Usuario* contacto = red.buscarUsuario(idContacto);
    if (contacto == nullptr) return;

    while (true) {
        string texto;
        limpiarZonaContenido();
        ubicarTitulo(); cout << "NUEVO MENSAJE";
        separador();
        ubicar(55, 14); cout << "Para: " << recortar(contacto->getNombreCompleto(), 55);
        ubicar(55, 16); cout << "Mensaje (max. 58 caracteres):";
        ubicar(55, 20); cout << "ENTER: enviar     ESC: cancelar";

        if (!leerCampoEn(55, 17, RedProfesional::MAX_MENSAJE, texto)) return;

        int idMensaje = red.enviarMensaje(idSesion, idContacto, texto);
        if (idMensaje >= 0) {
            GestorArchivos::guardarTodo(red);
            avisoMensajes("Mensaje enviado correctamente");
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// Historial entre dos contactos. Se muestran cuatro mensajes por pagina.
// Al abrir la conversacion, los mensajes recibidos pendientes pasan a leidos.
void conversacionMensajes(RedProfesional& red, int idSesion, int idContacto) {
    const Usuario* contacto = red.buscarUsuario(idContacto);
    if (contacto == nullptr) return;

    uint marcados = red.marcarConversacionLeida(idSesion, idContacto);
    if (marcados > 0) GestorArchivos::guardarTodo(red);

    int pagina = -1; // -1 significa abrir directamente en los mensajes mas recientes.

    while (true) {
        Lista<Mensaje> conversacion = red.obtenerConversacion(idSesion, idContacto);
        int total = (int)conversacion.longitud();
        int paginas = (total + 3) / 4;

        if (pagina < 0) pagina = (paginas > 0 ? paginas - 1 : 0);
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "CONVERSACION CON " << recortar(contacto->getNombreCompleto(), 42);
        if (paginas > 1) cout << "  " << pagina + 1 << "/" << paginas;
        separador();

        if (total == 0) {
            ubicar(55, 15); cout << "Aun no hay mensajes en esta conversacion";
            ubicar(55, 17); cout << "Presiona ENTER para enviar el primero";
        }

        int i = 0;
        for (Mensaje& m : conversacion) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 13 + pos * 3;
                bool mio = m.getIdEmisor() == idSesion;
                string autor = mio ? "Tu" : contacto->getNombre();

                ubicar(55, y); cout << recortar(autor, 23) << "  [" << m.getFecha() << "]";
                ubicar(57, y + 1); cout << recortar(m.getTexto(), 59);
            }
            i++;
        }

        ubicar(55, 25); cout << TEXTO_GRIS << "<- -> historial     ENTER: escribir     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) pagina--;
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) pagina++;
        else if (tecla == TECLA_ENTER) {
            formularioNuevoMensaje(red, idSesion, idContacto);
            // Despues de enviar, volver a la ultima pagina para ver el mensaje nuevo.
            pagina = -1;
        }
    }
}

// Bandeja de mensajes. Como solo se puede escribir a conexiones directas,
// los contactos funcionan como lista de conversaciones. Tambien se muestran
// contactos sin historial para poder iniciar un chat nuevo desde aqui.
void seccionMensajes(RedProfesional& red, int idSesion) {
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        Lista<int> contactos = red.contactosOrdenadosPorNombre(idSesion);
        int total = (int)contactos.longitud();
        int paginas = (total + 3) / 4;
        if (paginas == 0) pagina = 0;
        else if (pagina >= paginas) pagina = paginas - 1;

        int inicio = pagina * 4;
        int enPagina = total - inicio;
        if (enPagina > 4) enPagina = 4;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        uint noLeidosTotal = red.cantidadMensajesNoLeidos(idSesion);

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MENSAJES (" << noLeidosTotal << " sin leer)";
        if (paginas > 1) cout << "  Pagina " << pagina + 1 << " de " << paginas << " (<- ->)";
        separadorConOrden("QuickSort por nombre");

        if (total == 0) {
            ubicar(55, 14); cout << "No tienes contactos para iniciar una conversacion";
            ubicar(55, 16); cout << "Primero agrega conexiones desde Mi red";
        }

        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (int& idContacto : contactos) {
            if (i >= inicio && i < inicio + 4) {
                int pos = i - inicio;
                int y = 14 + pos * 3;
                idsPagina[pos] = idContacto;
                const Usuario* u = red.buscarUsuario(idContacto);

                if (u != nullptr) {
                    uint nuevos = red.cantidadMensajesNoLeidosDe(idSesion, idContacto);
                    uint cantidad = red.cantidadMensajesEntre(idSesion, idContacto);
                    string estado;
                    if (nuevos > 0) estado = " [" + std::to_string(nuevos) + " nuevo" + (nuevos == 1 ? "" : "s") + "]";
                    else if (cantidad == 0) estado = " [sin mensajes]";
                    else estado = " [" + std::to_string(cantidad) + " mensajes]";

                    ubicar(58, y); cout << recortar(u->getNombreCompleto() + estado, 58);
                    ubicar(58, y + 1); cout << recortar(valorOVacio(u->getTitular()), 58);
                }
            }
            i++;
        }

        if (enPagina > 0) ubicar(55, 14 + seleccion * 3), cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: abrir conversacion     ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0 && idsPagina[seleccion] != 0)
            conversacionMensajes(red, idSesion, idsPagina[seleccion]);
    }
}

// ======================= Individuo: Notificaciones =======================

// Muestra el contenido completo de una notificacion. Al abrirla se marca como leida
// y se guarda el cambio para que el estado se conserve al reiniciar el programa.
void detalleNotificacion(RedProfesional& red, int idSesion, int idNotificacion) {
    Usuario* usuario = red.buscarUsuario(idSesion);
    if (usuario == nullptr) return;

    usuario->marcarNotificacionLeida(idNotificacion);
    GestorArchivos::guardarTodo(red);

    Notificacion seleccionada;
    bool encontrada = false;
    usuario->paraCadaNotificacion([&](const Notificacion& n) {
        if (n.getId() == idNotificacion) {
            seleccionada = n;
            encontrada = true;
        }
        });
    if (!encontrada) return;

    limpiarZonaContenido();
    ubicarTitulo(); cout << "DETALLE DE NOTIFICACION";
    separador();
    ubicar(55, 14); cout << "Tipo:";
    ubicar(67, 14); cout << seleccionada.tipoToString();
    ubicar(55, 15); cout << "Fecha:";
    ubicar(67, 15); cout << seleccionada.getFecha();
    ubicar(55, 17); cout << "Mensaje:";

    string mensaje = seleccionada.getMensaje();
    const int ancho = 58;
    int y = 18;
    for (int inicio = 0; inicio < (int)mensaje.length() && y <= 22; inicio += ancho, y++)
        ubicar(58, y), cout << mensaje.substr(inicio, ancho);

    ubicar(55, 25); cout << TEXTO_GRIS << "ESC: volver a notificaciones" << COLOR_NORMAL;
    while (leerTecla() != TECLA_ESC) {}
}

// Bandeja de notificaciones. Se muestran primero las mas recientes.
// ENTER abre y marca una como leida; L marca todo el historial como leido.
void seccionNotificaciones(RedProfesional& red, int idSesion) {
    Usuario* usuario = red.buscarUsuario(idSesion);
    if (usuario == nullptr) return;

    int pagina = 0;
    int seleccion = 0;
    const int porPagina = 4;

    while (true) {
        // La cola se conserva en FIFO, pero para la interfaz se copia a una lista
        // insertando al inicio, de modo que lo mas nuevo aparezca primero.
        Lista<Notificacion> ordenadas;
        usuario->paraCadaNotificacion([&](const Notificacion& n) {
            ordenadas.agregaInicial(n);
            });

        int total = (int)ordenadas.longitud();
        int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;
        if (pagina >= paginas) pagina = paginas - 1;
        if (pagina < 0) pagina = 0;

        int inicio = pagina * porPagina;
        int enPagina = total - inicio;
        if (enPagina > porPagina) enPagina = porPagina;
        if (enPagina <= 0) seleccion = 0;
        else if (seleccion >= enPagina) seleccion = enPagina - 1;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "NOTIFICACIONES" << COLOR_NORMAL;
        ubicar(55, 12); cout << "Nuevas: " << usuario->cantidadNotificacionesNoLeidas()
            << "   Total: " << usuario->cantidadNotificaciones();

        if (total == 0) {
            ubicar(55, 15); cout << "No tienes notificaciones.";
        }
        else {
            for (int i = 0; i < enPagina; i++) {
                const Notificacion& n = ordenadas.obtenerPos(inicio + i);
                int y = 14 + i * 2;
                ubicar(58, y);
                cout << (n.estaLeida() ? "[LEIDA] " : "[NUEVA] ")
                    << recortar(n.tipoToString(), 46);
                ubicar(58, y + 1);
                cout << recortar(n.getMensaje(), 52) << "  " << n.getFecha();
            }
            ubicar(55, 14 + seleccion * 2); cout << flechaSeleccion();
        }

        ubicar(55, 23); cout << "Pagina " << (pagina + 1) << "/" << paginas;
        ubicar(55, 24); cout << "ENTER: abrir   L: marcar todas leidas";
        ubicar(55, 25); cout << TEXTO_GRIS << "Flechas: navegar/cambiar pagina   ESC: volver" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if ((tecla == 'l' || tecla == 'L') && total > 0) {
            usuario->marcarTodasNotificacionesLeidas();
            GestorArchivos::guardarTodo(red);
        }
        else if (tecla == TECLA_ENTER && enPagina > 0) {
            int idNotificacion = ordenadas.obtenerPos(inicio + seleccion).getId();
            detalleNotificacion(red, idSesion, idNotificacion);
        }
    }
}

// ======================= Individuo: Grupos =======================

// Formulario para crear un grupo. Quien lo crea queda como su primer miembro.
// Devuelve true si el grupo se creo.
bool formularioGrupo(RedProfesional& red, int idSesion) {
    string nombre, especialidad, descripcion;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "CREAR GRUPO";
        separador();
        ubicar(55, 14); cout << "Nombre:";
        ubicar(55, 16); cout << "Especialidad:";
        ubicar(55, 18); cout << "Descripcion:";
        ubicar(55, 20); cout << "(la descripcion es opcional)";

        if (!leerCampoEn(69, 14, RedProfesional::MAX_GRUPO, nombre)) return false;
        if (!leerCampoEn(69, 16, RedProfesional::MAX_ESPECIALIDAD, especialidad)) return false;
        if (!leerCampoEn(69, 18, RedProfesional::MAX_DESCRIPCION_GRUPO, descripcion)) return false;

        int idGrupo = red.crearGrupo(nombre, descripcion, especialidad);
        if (idGrupo != -1) {
            red.unirseAGrupo(idSesion, idGrupo);
            GestorArchivos::guardarTodo(red);
            return true;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return false;
    }
}

// Grupos profesionales, 3 por pagina. Cada grupo muestra su especialidad,
// la cantidad de miembros y sus nombres. ENTER une o saca al usuario del grupo.
// La ultima opcion de cada pagina es Crear grupo.
void seccionGrupos(RedProfesional& red, int idSesion) {
    int seleccion = 0;
    int pagina = 0;
    while (true) {
        Lista<GrupoProfesional> grupos;
        red.paraCadaGrupo([&grupos](const GrupoProfesional& g) { grupos.agregaFinal(g); });

        int total = (int)grupos.longitud();
        int paginas = total == 0 ? 1 : (total + 2) / 3;
        if (pagina >= paginas) pagina = paginas - 1;
        int enPagina = total - pagina * 3;
        if (enPagina > 3) enPagina = 3;
        if (seleccion > enPagina) seleccion = enPagina;   // enPagina = Crear grupo
        if (seleccion < 0) seleccion = 0;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "GRUPOS PROFESIONALES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separador();
        if (total == 0) { ubicar(58, 14); cout << "Todavia no hay grupos en la red"; }

        // Cada grupo ocupa 3 filas y deja 1 libre: filas 13, 17 y 21.
        int idsPagina[3] = { 0, 0, 0 };
        bool esMiembro[3] = { false, false, false };
        int i = 0;
        for (GrupoProfesional& g : grupos) {
            if (i >= pagina * 3 && i < pagina * 3 + 3) {
                int posicion = i - pagina * 3;
                int y = 13 + posicion * 4;
                idsPagina[posicion] = g.getId();
                esMiembro[posicion] = g.esMiembro(idSesion);

                string nombres = "";
                g.paraCadaMiembro([&red, &nombres](const int& idMiembro) {
                    if (nombres != "") nombres = nombres + ", ";
                    nombres = nombres + red.nombreDe(idMiembro);
                    });

                ubicar(58, y);     cout << recortar(g.getNombre() + " (" + g.getEspecialidad() + ")", 44);
                ubicar(104, y);    cout << (esMiembro[posicion] ? "Miembro" : "");
                ubicar(60, y + 1); cout << recortar(valorOVacio(g.getDescripcion()), 58);
                ubicar(60, y + 2); cout << g.getCantidadMiembros() << " miembro(s): " << recortar(nombres, 44);
            }
            i++;
        }
        ubicar(58, 25); cout << "Crear grupo";
        ubicar(55, seleccion == enPagina ? 25 : 13 + seleccion * 4); cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && seleccion == enPagina) {
            // El grupo nuevo queda al final: se muestra la ultima pagina.
            if (formularioGrupo(red, idSesion)) { pagina = total / 3; seleccion = total % 3; }
        }
        else if (tecla == TECLA_ENTER) {
            int idGrupo = idsPagina[seleccion];
            bool salir = esMiembro[seleccion];
            limpiarZonaContenido();
            ubicarTitulo(); cout << "GRUPOS PROFESIONALES" << COLOR_NORMAL;
            if (!confirmarZona(14, salir ? "Salir de este grupo?" : "Unirte a este grupo?")) continue;
            bool correcto = salir ? red.salirDeGrupo(idSesion, idGrupo) : red.unirseAGrupo(idSesion, idGrupo);
            if (correcto) GestorArchivos::guardarTodo(red);
            else mostrarErrorZona(red.getUltimoError());
        }
    }
}

// ---------- Directorio de empresas (ABB por nombre) ----------

void mostrarDetalleEmpresaDirectorio(RedProfesional& red, int idEmpresa) {
    const Empresa* empresa = red.obtenerEmpresa(idEmpresa);
    if (empresa == nullptr) return;

    Lista<Vacante> vacantes;
    red.paraCadaVacanteDe(idEmpresa, [&vacantes](const Vacante& vacante) {
        vacantes.agregaFinal(vacante);
        });

    int total = (int)vacantes.longitud();
    int pagina = 0;
    const int porPagina = 3;
    int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;

    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "DETALLE DE EMPRESA";
        separador();
        ubicar(55, 14); cout << "Nombre:";   ubicar(68, 14); cout << recortar(empresa->getNombre(), 48);
        ubicar(55, 15); cout << "Sector:";   ubicar(68, 15); cout << valorOVacio(empresa->getSector());
        ubicar(55, 16); cout << "Distrito:"; ubicar(68, 16); cout << valorOVacio(empresa->getUbicacion());
        ubicar(55, 17); cout << "Vacantes registradas: " << total;
        if (paginas > 1) cout << "   Pagina " << pagina + 1 << " de " << paginas << " (<- ->)";

        if (total == 0) {
            ubicar(55, 20); cout << "Esta empresa aun no registra vacantes";
        }
        else {
            int i = 0;
            for (Vacante& vacante : vacantes) {
                if (i >= pagina * porPagina && i < pagina * porPagina + porPagina) {
                    int y = 19 + (i - pagina * porPagina) * 2;
                    ubicar(58, y); cout << recortar(vacante.getTitulo(), 42);
                    ubicar(103, y); cout << (vacante.estaActiva() ? "Activa" : "Cerrada");
                    ubicar(58, y + 1); cout << "Modalidad: " << recortar(valorOVacio(vacante.getModalidad()), 24);
                }
                i++;
            }
        }
        ubicar(55, 25); cout << TEXTO_GRIS << "Flechas: cambiar pagina     ESC: volver al directorio" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) pagina--;
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) pagina++;
    }
}

// El ABB entrega las empresas en orden alfabetico mediante recorrido inorden.
void seccionDirectorioEmpresas(RedProfesional& red) {
    Lista<IndiceEmpresa> empresas = red.directorioEmpresasOrdenado();
    int total = (int)empresas.longitud();
    const int porPagina = 8;
    int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        int enPagina = total - pagina * porPagina;
        if (enPagina > porPagina) enPagina = porPagina;
        if (seleccion >= enPagina) seleccion = enPagina > 0 ? enPagina - 1 : 0;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "DIRECTORIO DE EMPRESAS (" << total << ")";
        if (paginas > 1) cout << "   Pagina " << pagina + 1 << " de " << paginas << " (<- ->)";
        separadorConOrden("ABB: recorrido inorden por nombre");

        if (total == 0) {
            ubicar(55, 15); cout << "No hay empresas registradas";
            ubicar(55, 25); cout << TEXTO_GRIS << "ESC: volver" << COLOR_NORMAL;
        }
        else {
            int i = 0;
            for (IndiceEmpresa& empresa : empresas) {
                if (i >= pagina * porPagina && i < pagina * porPagina + porPagina) {
                    int posicion = i - pagina * porPagina;
                    int y = 14 + posicion;
                    ubicar(58, y); cout << recortar(empresa.getNombre(), 48);
                    ubicar(108, y); cout << "ID " << empresa.getId();
                }
                i++;
            }
            ubicar(55, 14 + seleccion); cout << flechaSeleccion();
            ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: ver empresa     ESC: volver" << COLOR_NORMAL;
        }

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0) {
            int idSeleccionado = 0;
            int i = 0;
            for (IndiceEmpresa& empresa : empresas) {
                if (i == pagina * porPagina + seleccion) {
                    idSeleccionado = empresa.getId();
                    break;
                }
                i++;
            }
            if (idSeleccionado != 0) mostrarDetalleEmpresaDirectorio(red, idSeleccionado);
        }
    }
}

// ======================= Individuo =======================

void dibujarEncabezadoIndividuo(RedProfesional& red, int idSesion) {
    const Usuario* usuario = red.buscarUsuario(idSesion);
    if (usuario == nullptr) return;

    ubicar(109, 0); escribirColor(RedProfesional::fechaHoy(), TEXTO_GRIS);

    // Tarjeta del usuario arriba a la derecha.
    dibujarAvatar(72, 1, usuario->getNombre(), usuario->getApellido());
    ubicar(81, 1); escribirColor(recortar(usuario->getNombreCompleto(), 36), TEXTO_ARENA);
    ubicar(81, 2); escribirColor(recortar(usuario->getTitular(), 36), TEXTO_GRIS);
    ubicar(81, 3); escribirColor("ID " + std::to_string(usuario->getId()), TEXTO_LINEA);

    // El contador va en terracota si hay algo nuevo y en marron si es 0.
    int notificaciones = (int)usuario->cantidadNotificacionesNoLeidas();
    int mensajes = (int)red.cantidadMensajesNoLeidos(idSesion);
    ubicar(72, 5); cout << chip(notificaciones); escribirColor(" notificaciones", TEXTO_GRIS);
    ubicar(98, 5); cout << chip(mensajes); escribirColor(" mensajes", TEXTO_GRIS);

    cout << TEXTO_LINEA << LINEAS_ON;
    ubicar(1, 8); cout << string(118, 'q');
    cout << LINEAS_OFF << COLOR_NORMAL;
}

void dibujarOpcionesIndividuo() {
    dibujarPanelMenu();
    ubicar(5, 12); cout << "Mi perfil";
    ubicar(5, 13); cout << "Mis certificaciones";
    ubicar(5, 14); cout << "Mis postulaciones";
    ubicar(5, 15); cout << "Ver recomendaciones";
    ubicar(5, 16); cout << "Mi red";
    ubicar(5, 17); cout << "Publicaciones";
    ubicar(5, 18); cout << "Mis publicaciones";
    ubicar(5, 19); cout << "Empleos";
    ubicar(5, 20); cout << "Mensajes";
    ubicar(5, 21); cout << "Notificaciones";
    ubicar(5, 22); cout << "Grupos";
    ubicar(5, 23); cout << "Directorio empresas";
    ubicar(5, 25); cout << "Cerrar sesion";
}

// Fila de cada opcion: 0 a 11 van de la fila 11 a la 22; Cerrar sesion (12) va en la 23.
int filaOpcionIndividuo(int opcion) {
    if (opcion == 12) return 25;
    return 12 + opcion;
}

// Aqui se conecta cada opcion del menu de individuo con su seccion funcional.
void abrirSeccionIndividuo(RedProfesional& red, int idSesion, int opcion) {
    switch (opcion) {
    case 0: seccionMiPerfil(red, idSesion); break;
    case 1: seccionMisCertificaciones(red, idSesion); break;
    case 2: seccionMisPostulaciones(red, idSesion); break;
    case 3: seccionRecomendaciones(red, idSesion); break;
    case 4: seccionMiRed(red, idSesion); break;
    case 5: seccionPublicaciones(red, idSesion, false); break;   // todas las de la red
    case 6: seccionPublicaciones(red, idSesion, true); break;    // solo las mias
    case 7: seccionEmpleos(red, idSesion); break;
    case 8: seccionMensajes(red, idSesion); break;
    case 9: seccionNotificaciones(red, idSesion); break;
    case 10: seccionGrupos(red, idSesion); break;
    case 11: seccionDirectorioEmpresas(red); break;
    default: break;
    }
}

// Textos del menu lateral de persona, en el mismo orden que filaOpcionIndividuo.
string opcionesIndividuo[13] = {
    "Mi perfil", "Mis certificaciones", "Mis postulaciones", "Ver recomendaciones",
    "Mi red", "Publicaciones", "Mis publicaciones", "Empleos", "Mensajes",
    "Notificaciones", "Grupos", "Directorio empresas", "Cerrar sesion"
};

// Menu del individuo. Termina cuando elige Cerrar sesion.
void menuIndividuo(RedProfesional& red, int idSesion) {
    int opcion = 0;
    while (true) {
        // Se dibuja todo de nuevo al volver de una seccion
        // (por si cambio algo del encabezado, como las notificaciones).
        limpiarPantalla();
        dibujarLogoPequeno();
        dibujarEncabezadoIndividuo(red, idSesion);
        dibujarRuta("");
        dibujarOpcionesIndividuo();
        dibujarPie();

        // Mover la flecha y la barra hasta que se presione ENTER.
        while (true) {
            dibujarOpcionMenu(filaOpcionIndividuo(opcion), opcionesIndividuo[opcion], true);

            int tecla = leerTecla();
            if (tecla == TECLA_ENTER) break;

            int anterior = opcion;
            if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
            else if (tecla == TECLA_ABAJO && opcion < 12) opcion++;

            // Se borra la flecha y la barra de la opcion anterior.
            if (opcion != anterior) {
                dibujarOpcionMenu(filaOpcionIndividuo(anterior), opcionesIndividuo[anterior], false);
            }
        }

        if (opcion == 12) return;   // Cerrar sesion: vuelve al inicio de todo
        dibujarRuta(opcionesIndividuo[opcion]);
        abrirSeccionIndividuo(red, idSesion, opcion);
    }
}

// ======================= Empresa =======================

// Postulantes que esperan en las vacantes activas de la empresa.
// En conPendientes deja cuantas vacantes tienen al menos uno.
int contarPorRevisar(RedProfesional& red, int idEmpresa, int& conPendientes) {
    int total = 0;
    conPendientes = 0;
    red.paraCadaVacanteDe(idEmpresa, [&total, &conPendientes](const Vacante& v) {
        if (!v.estaActiva() || v.cantidadPorRevisar() == 0) return;
        total += (int)v.cantidadPorRevisar();
        conPendientes++;
        });
    return total;
}

int contarContrataciones(RedProfesional& red, int idEmpresa) {
    int total = 0;
    red.paraCadaContratacion(idEmpresa, [&total](const Postulacion&) { total++; });
    return total;
}

void dibujarEncabezadoEmpresa(RedProfesional& red, int idSesion) {
    const Empresa* empresa = red.obtenerEmpresa(idSesion);
    if (empresa == nullptr) return;

    ubicar(109, 0); escribirColor(RedProfesional::fechaHoy(), TEXTO_GRIS);

    string detalle = empresa->getSector();
    if (empresa->getSector() != "" && empresa->getUbicacion() != "") detalle += " - ";
    detalle += empresa->getUbicacion();
    dibujarAvatar(72, 1, empresa->getNombre(), "");
    ubicar(81, 1); escribirColor(recortar(empresa->getNombre(), 36), TEXTO_ARENA);
    ubicar(81, 2); escribirColor(recortar(detalle, 36), TEXTO_GRIS);
    ubicar(81, 3); escribirColor("ID " + std::to_string(empresa->getId()), TEXTO_LINEA);

    // Contadores como los del individuo: terracota si hay algo y marron si es 0.
    int conPendientes = 0;
    ubicar(72, 5); cout << chip(contarPorRevisar(red, idSesion, conPendientes)); escribirColor(" por revisar", TEXTO_GRIS);
    ubicar(98, 5); cout << chip(contarContrataciones(red, idSesion)); escribirColor(" contrataciones", TEXTO_GRIS);

    cout << TEXTO_LINEA << LINEAS_ON;
    ubicar(1, 8); cout << string(118, 'q');
    cout << LINEAS_OFF << COLOR_NORMAL;
}

// Espera ENTER o ESC (para avisos que solo hay que leer).
void esperarEnter() {
    while (true) {
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER || tecla == TECLA_ESC) return;
    }
}

// Opciones en una sola fila con la elegida resaltada (modalidad, nivel).
// Las flechas izquierda y derecha cambian, ENTER acepta y ESC cancela.
bool elegirOpcionEn(int x, int y, string opciones[], int cantidad, int& elegida) {
    while (true) {
        ubicar(x, y);
        for (int i = 0; i < cantidad; i++) {
            if (i == elegida) cout << COLOR_ARENA << TEXTO_OSCURO;
            else cout << TEXTO_GRIS;
            cout << " " << opciones[i] << " " << COLOR_NORMAL << " ";
        }
        int tecla = leerTecla();
        if (tecla == TECLA_ENTER) return true;
        if (tecla == TECLA_ESC) return false;
        if (tecla == TECLA_IZQUIERDA && elegida > 0) elegida--;
        else if (tecla == TECLA_DERECHA && elegida < cantidad - 1) elegida++;
    }
}

// ---------- Panel de inicio ----------

// Resumen que la empresa ve al entrar, en la zona de contenido.
// Las vacantes con postulantes esperando salen en el orden del AVL (por titulo).
void dibujarPanelEmpresa(RedProfesional& red, int idSesion) {
    const Empresa* empresa = red.obtenerEmpresa(idSesion);
    if (empresa == nullptr) return;

    int activas = 0;
    red.paraCadaVacanteDe(idSesion, [&activas](const Vacante& v) {
        if (v.estaActiva()) activas++;
        });
    int conPendientes = 0;
    int porRevisar = contarPorRevisar(red, idSesion, conPendientes);

    limpiarZonaContenido();
    ubicarTitulo(); cout << "PANEL DE " << recortar(empresa->getNombre(), 50);
    separador();
    ubicar(55, 14); cout << "Postulantes por revisar";
    ubicar(82, 14); escribirColor(std::to_string(porRevisar), porRevisar > 0 ? TEXTO_TERRACOTA : TEXTO_GRIS);
    if (porRevisar > 0) escribirColor("   en " + std::to_string(conPendientes) + " vacante(s)", TEXTO_GRIS);
    ubicar(55, 15); cout << "Vacantes activas";  ubicar(82, 15); cout << activas;
    ubicar(55, 16); cout << "Contrataciones";    ubicar(82, 16); cout << contarContrataciones(red, idSesion);

    if (porRevisar == 0) {
        ubicar(55, 19); escribirColor("Todo al dia: no hay postulantes esperando.", TEXTO_VERDE);
        return;
    }

    ubicar(55, 18); escribirColor("Esperando revision:", TEXTO_GRIS);
    Lista<Vacante> mias = red.vacantesOrdenadasDe(idSesion);
    int fila = 19;
    int restantes = 0;
    for (Vacante& v : mias) {
        if (!v.estaActiva() || v.cantidadPorRevisar() == 0) continue;
        if (fila > 22) { restantes++; continue; }
        ubicar(57, fila); cout << recortar(v.getTitulo(), 38);
        ubicar(98, fila); escribirColor(std::to_string(v.cantidadPorRevisar()) + " por revisar", TEXTO_AMBAR);
        fila++;
    }
    if (restantes > 0) {
        ubicar(57, fila); escribirColor("y " + std::to_string(restantes) + " vacante(s) mas", TEXTO_GRIS);
    }
    ubicar(55, 25); escribirColor("Entra a Revisar postulantes para atenderlos en orden", TEXTO_GRIS);
}

// ---------- Publicar vacante ----------

// La modalidad se elige con flechas para que todas las vacantes usen los mismos valores.
void formularioVacante(RedProfesional& red, int idSesion) {
    string modalidades[3] = { "Presencial", "Hibrido", "Remoto" };
    string titulo, descripcion1, descripcion2, requisitos;
    int modalidad = 0;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "PUBLICAR VACANTE";
        separador();
        ubicar(55, 13); cout << "Titulo:";
        ubicar(55, 15); cout << "Modalidad:";
        ubicar(55, 17); cout << "Descripcion:";
        ubicar(55, 20); cout << "Requisitos:";
        ubicar(55, 21); cout << "(separados por comas, ej: C++, SQL, Git)";

        if (!leerCampoEn(69, 13, 40, titulo)) return;
        ubicar(69, 16); escribirColor("<- -> para cambiar, ENTER para seguir", TEXTO_GRIS);
        if (!elegirOpcionEn(69, 15, modalidades, 3, modalidad)) return;
        ubicar(69, 16); cout << string(40, ' ');
        if (!leerCampoEn(69, 17, 48, descripcion1)) return;
        if (!leerCampoEn(69, 18, 48, descripcion2)) return;
        if (!leerCampoEn(69, 20, 48, requisitos)) return;

        string descripcion = descripcion1;
        if (descripcion2 != "") descripcion = descripcion + " " + descripcion2;

        if (!confirmarZona(22, "Publicar esta vacante?")) return;
        if (red.publicarVacante(idSesion, titulo, descripcion, requisitos, modalidades[modalidad]) != -1) {
            GestorArchivos::guardarTodo(red);
            borrarZona(55, 22, 64, 2);
            ubicar(55, 22); escribirColor("Vacante publicada: ya aparece en Empleos para los usuarios.", TEXTO_VERDE);
            ubicar(55, 23); cout << "ENTER: continuar";
            esperarEnter();
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

// ---------- Revisar postulantes (cola de la vacante) ----------

// Muestra al primero de la cola SIN sacarlo y la empresa decide con flechas o con una tecla:
//   A aceptar y R rechazar lo sacan de la cola (piden confirmacion y avisan al postulante),
//   D revisar despues lo pasa al final (rotar) y P abre su perfil.
// Tambien muestra quienes siguen, recorriendo la cola sin sacar a nadie.
void revisarPostulantes(RedProfesional& red, int idSesion, int idVacante) {
    string acciones[4] = { "Aceptar", "Rechazar", "Revisar despues", "Ver perfil completo" };
    string letras[4] = { "A", "R", "D", "P" };
    int opcion = 0;
    while (true) {
        const Vacante* vacante = red.obtenerVacante(idVacante);
        if (vacante == nullptr) return;
        const Postulacion* postulacion = red.verSiguientePostulacion(idSesion, idVacante);

        limpiarZonaContenido();
        ubicarTitulo(); cout << recortar(vacante->getTitulo(), 40) << " - En cola: " << vacante->cantidadPorRevisar();
        separadorConOrden("Cola: orden de llegada");

        if (postulacion == nullptr) {
            int aceptados = 0, rechazados = 0;
            red.paraCadaPostulacionAVacante(idVacante, [&aceptados, &rechazados](const Postulacion& p) {
                if (p.getEstado() == EstadoPostulacion::Aceptada) aceptados++;
                else if (p.getEstado() == EstadoPostulacion::Rechazada) rechazados++;
                });
            ubicar(55, 14); escribirColor("No quedan postulantes por revisar en esta vacante.", TEXTO_VERDE);
            ubicar(55, 16); cout << "Aceptados: " << aceptados << "     Rechazados: " << rechazados;
            ubicar(55, 25); escribirColor("ENTER: volver", TEXTO_GRIS);
            esperarEnter();
            return;
        }

        int idUsuario = postulacion->getIdUsuario();
        const Usuario* usuario = red.buscarUsuario(idUsuario);
        if (usuario == nullptr) return;
        string nombre = usuario->getNombreCompleto();
        int compatibilidad = red.calcularCompatibilidad(idUsuario, idVacante);
        string faltantes = red.requisitosFaltantes(idUsuario, idVacante);

        ubicar(55, 14); escribirColor(recortar(nombre, 38), TEXTO_ARENA);
        ubicar(96, 14); escribirColor("Postulo: " + postulacion->getFecha(), TEXTO_GRIS);
        ubicar(55, 15); cout << recortar(valorOVacio(usuario->getTitular()) + " - " + valorOVacio(usuario->getUbicacion()), 63);
        ubicar(55, 16); cout << "Habilidades:    " << recortar(valorOVacio(textoHabilidades(red, idUsuario)), 47);
        ubicar(55, 17); cout << "Compatibilidad: " << barraPintada(compatibilidad);
        if (compatibilidad < COMPATIBILIDAD_MINIMA) cout << TEXTO_AMBAR << "  (baja)" << COLOR_NORMAL;
        ubicar(55, 18);
        if (faltantes == "") escribirColor("Cumple todos los requisitos de la vacante", TEXTO_VERDE);
        else { cout << "Le falta:       "; escribirColor(recortar(faltantes, 47), TEXTO_AMBAR); }

        // Los que siguen despues del primero.
        string siguientes = "";
        int posicion = 0;
        vacante->paraCadaPostulacionPorRevisar([&red, &siguientes, &posicion](const int& idPostulacion) {
            posicion++;
            if (posicion == 1) return;
            const Postulacion* p = red.obtenerPostulacion(idPostulacion);
            if (p == nullptr) return;
            if (siguientes != "") siguientes += ", ";
            siguientes += red.nombreDe(p->getIdUsuario());
            });
        ubicar(55, 19); escribirColor("Siguen: " + recortar(siguientes == "" ? "nadie mas" : siguientes, 55), TEXTO_GRIS);

        // Cada accion se elige con flechas y ENTER, o directo con su letra.
        for (int i = 0; i < 4; i++) {
            ubicar(58, 21 + i); cout << acciones[i];
            ubicar(80, 21 + i); escribirColor("(" + letras[i] + ")", TEXTO_GRIS);
        }
        ubicar(55, 21 + opcion); cout << flechaSeleccion();

        int tecla = leerTecla();
        int accion = -1;
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
        else if (tecla == TECLA_ABAJO && opcion < 3) opcion++;
        else if (tecla == TECLA_ENTER) accion = opcion;
        else if (tecla == 'a' || tecla == 'A') accion = 0;
        else if (tecla == 'r' || tecla == 'R') accion = 1;
        else if (tecla == 'd' || tecla == 'D') accion = 2;
        else if (tecla == 'p' || tecla == 'P') accion = 3;

        if (accion == -1) continue;
        if (accion == 3) {
            mostrarPerfil(red, idUsuario, "PERFIL DEL POSTULANTE");
            continue;
        }

        borrarZona(55, 21, 64, 5);
        if (accion == 2) {
            if (vacante->cantidadPorRevisar() == 1) {
                ubicar(55, 21); cout << recortar(nombre, 40) << " es el unico en la cola.";
            }
            else {
                red.rotarPostulacionesVacante(idVacante);
                GestorArchivos::guardarTodo(red);
                ubicar(55, 21); cout << recortar(nombre, 40) << " paso al final de la cola.";
            }
        }
        else {
            bool aceptar = (accion == 0);
            string pregunta = string(aceptar ? "Aceptar" : "Rechazar") + " a " + recortar(nombre, 40) + "?";
            if (!confirmarZona(21, pregunta)) continue;
            red.revisarSiguientePostulacion(idSesion, idVacante, aceptar);
            GestorArchivos::guardarTodo(red);
            borrarZona(55, 21, 64, 2);
            ubicar(55, 21);
            if (aceptar) escribirColor("Postulacion aceptada: " + recortar(nombre, 40), TEXTO_VERDE);
            else escribirColor("Postulacion rechazada: " + recortar(nombre, 40), TEXTO_ERROR);
            ubicar(55, 22); cout << "Se le envio una notificacion con el resultado.";
        }
        ubicar(55, 24); cout << "ENTER: continuar";
        esperarEnter();
        opcion = 0;
    }
}

// ---------- Todos los postulantes de una vacante ----------

// Historial de la vacante en orden de llegada, con el estado de cada postulacion.
// ENTER abre el perfil del postulante elegido.
void seccionHistorialVacante(RedProfesional& red, int idVacante) {
    const Vacante* vacante = red.obtenerVacante(idVacante);
    if (vacante == nullptr) return;

    Lista<int> ids;   // ids de las postulaciones
    red.paraCadaPostulacionAVacante(idVacante, [&ids](const Postulacion& p) { ids.agregaFinal(p.getId()); });
    int total = (int)ids.longitud();
    const int porPagina = 8;
    int seleccion = 0;

    while (true) {
        int inicio = (seleccion / porPagina) * porPagina;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "POSTULANTES: " << recortar(vacante->getTitulo(), 34) << " (" << total << ")";
        separador();

        if (total == 0) {
            ubicar(55, 14); cout << "Esta vacante aun no recibe postulaciones";
            ubicar(55, 25); escribirColor("ESC: volver", TEXTO_GRIS);
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        ubicar(58, 14); escribirColor("Postulante", TEXTO_GRIS);
        ubicar(88, 14); escribirColor("Compat.", TEXTO_GRIS);
        ubicar(98, 14); escribirColor("Estado", TEXTO_GRIS);

        int idUsuarioElegido = -1;
        int i = 0;
        for (int& idPostulacion : ids) {
            if (i >= inicio && i < inicio + porPagina) {
                const Postulacion* p = red.obtenerPostulacion(idPostulacion);
                if (p != nullptr) {
                    int y = 15 + (i - inicio);
                    ubicar(58, y); cout << recortar(red.nombreDe(p->getIdUsuario()), 28);
                    ubicar(88, y); cout << red.calcularCompatibilidad(p->getIdUsuario(), idVacante) << "%";
                    ubicar(98, y); cout << estadoConColor(p->estadoToString());
                    if (i == seleccion) idUsuarioElegido = p->getIdUsuario();
                }
            }
            i++;
        }
        ubicar(55, 15 + seleccion - inicio); cout << flechaSeleccion();
        ubicar(55, 25); escribirColor("ENTER: ver perfil     ESC: volver", TEXTO_GRIS);

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < total - 1) seleccion++;
        else if (tecla == TECLA_ENTER && idUsuarioElegido != -1)
            mostrarPerfil(red, idUsuarioElegido, "PERFIL DEL POSTULANTE");
    }
}

// ---------- Detalle de una vacante ----------

void detalleVacante(RedProfesional& red, int idSesion, int idVacante) {
    int opcion = 0;
    while (true) {
        const Vacante* vacante = red.obtenerVacante(idVacante);
        if (vacante == nullptr) return;

        int aceptados = 0, rechazados = 0;
        red.paraCadaPostulacionAVacante(idVacante, [&aceptados, &rechazados](const Postulacion& p) {
            if (p.getEstado() == EstadoPostulacion::Aceptada) aceptados++;
            else if (p.getEstado() == EstadoPostulacion::Rechazada) rechazados++;
            });

        limpiarZonaContenido();
        ubicarTitulo(); cout << vacante->getTitulo();
        separador();
        ubicar(55, 13); cout << "Modalidad: " << valorOVacio(vacante->getModalidad())
            << "     Estado: " << (vacante->estaActiva() ? "Activa" : "Cancelada");
        escribirTextoPublicacion(vacante->getDescripcion(), 55, 14);
        ubicar(55, 16); cout << "Requisitos: " << recortar(valorOVacio(vacante->getRequisitos()), 52);
        ubicar(55, 17); cout << "Por revisar: " << vacante->cantidadPorRevisar()
            << "     Aceptados: " << aceptados << "     Rechazados: " << rechazados;
        ubicar(55, 25); escribirColor("ENTER: abrir     ESC: volver", TEXTO_GRIS);

        // Una vacante cancelada solo permite ver su historial.
        if (!vacante->estaActiva()) {
            ubicar(58, 19); cout << "Ver todos los postulantes";
            ubicar(55, 19); cout << flechaSeleccion();
            int tecla = leerTecla();
            if (tecla == TECLA_ESC) return;
            if (tecla == TECLA_ENTER) seccionHistorialVacante(red, idVacante);
            continue;
        }

        ubicar(58, 19); cout << "Revisar postulantes (" << vacante->cantidadPorRevisar() << ")";
        ubicar(58, 20); cout << "Ver todos los postulantes";
        ubicar(58, 21); cout << "Cancelar vacante";
        ubicar(55, 19 + opcion); cout << flechaSeleccion();

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
        else if (tecla == TECLA_ABAJO && opcion < 2) opcion++;
        else if (tecla == TECLA_ENTER) {
            if (opcion == 0) revisarPostulantes(red, idSesion, idVacante);
            else if (opcion == 1) seccionHistorialVacante(red, idVacante);
            else if (confirmarZona(23, "Cancelar la vacante? Los pendientes seran rechazados.")) {
                red.cancelarVacante(idSesion, idVacante);
                GestorArchivos::guardarTodo(red);
                opcion = 0;
            }
        }
    }
}

// ---------- Mis vacantes (AVL por titulo) ----------

void seccionMisVacantes(RedProfesional& red, int idSesion) {
    int seleccion = 0;
    int pagina = 0;
    while (true) {
        Lista<Vacante> mias = red.vacantesOrdenadasDe(idSesion);   // Recorrido inorden del AVL

        int total = (int)mias.longitud();
        int paginas = (total + 3) / 4;          // 4 vacantes por pagina
        if (pagina >= paginas && paginas > 0) pagina = paginas - 1;
        int enPagina = total - pagina * 4;
        if (enPagina > 4) enPagina = 4;
        if (seleccion >= enPagina) seleccion = enPagina - 1;
        if (seleccion < 0) seleccion = 0;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS VACANTES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separadorConOrden("AVL: recorrido inorden por titulo");

        if (total == 0) {
            ubicar(55, 14); cout << "Aun no has publicado vacantes";
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        // Cada vacante ocupa 2 filas y deja 1 libre: filas 14, 17, 20 y 23.
        int idsPagina[4] = { 0, 0, 0, 0 };
        int i = 0;
        for (Vacante& v : mias) {
            if (i >= pagina * 4 && i < pagina * 4 + 4) {
                int posicion = i - pagina * 4;
                int y = 14 + posicion * 3;
                idsPagina[posicion] = v.getId();
                ubicar(58, y);     cout << recortar(v.getTitulo(), 40);
                ubicar(104, y);    cout << (v.estaActiva() ? "Activa" : "Cancelada");
                ubicar(58, y + 1); cout << "Modalidad: " << recortar(valorOVacio(v.getModalidad()), 20) << "   ";
                escribirColor("Por revisar: " + std::to_string(v.cantidadPorRevisar()), v.cantidadPorRevisar() > 0 ? TEXTO_AMBAR : TEXTO_GRIS);
            }
            i++;
        }
        ubicar(55, 14 + seleccion * 3); cout << flechaSeleccion();
        ubicar(55, 25); escribirColor("ENTER: abrir     ESC: volver", TEXTO_GRIS);

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER) detalleVacante(red, idSesion, idsPagina[seleccion]);
    }
}

// ---------- Revisar postulantes (entrada directa) ----------

// Vacantes activas con postulantes esperando, en el orden del AVL (por titulo).
// ENTER abre la cola de la vacante elegida; al volver la lista se actualiza.
void seccionRevisarPostulantes(RedProfesional& red, int idSesion) {
    const int porPagina = 8;
    int seleccion = 0;
    while (true) {
        Lista<int> ids;
        Lista<Vacante> mias = red.vacantesOrdenadasDe(idSesion);   // recorrido inorden del AVL
        for (Vacante& v : mias) {
            if (v.estaActiva() && v.cantidadPorRevisar() > 0) ids.agregaFinal(v.getId());
        }
        int total = (int)ids.longitud();
        if (seleccion >= total) seleccion = total > 0 ? total - 1 : 0;
        int inicio = (seleccion / porPagina) * porPagina;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "REVISAR POSTULANTES";
        separadorConOrden("AVL: vacantes por titulo");

        if (total == 0) {
            ubicar(55, 14); escribirColor("Todo al dia: no hay postulantes esperando.", TEXTO_VERDE);
            ubicar(55, 15); cout << "Cuando alguien postule a tus vacantes aparecera aqui.";
            ubicar(55, 25); escribirColor("ESC: volver", TEXTO_GRIS);
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        ubicar(58, 14); escribirColor("Vacante", TEXTO_GRIS);
        ubicar(92, 14); escribirColor("En cola", TEXTO_GRIS);
        ubicar(103, 14); escribirColor("Desde", TEXTO_GRIS);

        int idElegida = -1;
        int i = 0;
        for (int& idVacante : ids) {
            if (i >= inicio && i < inicio + porPagina) {
                const Vacante* v = red.obtenerVacante(idVacante);
                const Postulacion* primera = red.verSiguientePostulacion(idSesion, idVacante);
                int y = 15 + (i - inicio);
                if (v != nullptr) {
                    ubicar(58, y); cout << recortar(v->getTitulo(), 32);
                    ubicar(92, y); escribirColor(std::to_string(v->cantidadPorRevisar()), TEXTO_AMBAR);
                }
                if (primera != nullptr) { ubicar(103, y); cout << primera->getFecha(); }
                if (i == seleccion) idElegida = idVacante;
            }
            i++;
        }
        ubicar(55, 15 + seleccion - inicio); cout << flechaSeleccion();
        ubicar(55, 25); escribirColor("ENTER: revisar     ESC: volver", TEXTO_GRIS);

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < total - 1) seleccion++;
        else if (tecla == TECLA_ENTER && idElegida != -1) revisarPostulantes(red, idSesion, idElegida);
    }
}

// ---------- Mis contrataciones ----------

// Postulantes aceptados en las vacantes de la empresa. ENTER abre su perfil.
void seccionMisContrataciones(RedProfesional& red, int idSesion) {
    Lista<Postulacion> contratadas;
    red.paraCadaContratacion(idSesion, [&contratadas](const Postulacion& p) { contratadas.agregaFinal(p); });
    int total = (int)contratadas.longitud();
    int paginas = (total + 3) / 4;          // 4 por pagina
    int seleccion = 0;

    while (true) {
        int pagina = seleccion / 4;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MIS CONTRATACIONES (" << total << ")";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separador();

        if (total == 0) {
            ubicar(55, 14); cout << "Aun no tienes contrataciones";
            ubicar(55, 15); escribirColor("Cuando aceptes a un postulante aparecera aqui.", TEXTO_GRIS);
            ubicar(55, 25); escribirColor("ESC: volver", TEXTO_GRIS);
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        int idElegido = -1;
        int i = 0;
        for (Postulacion& p : contratadas) {
            if (i >= pagina * 4 && i < pagina * 4 + 4) {
                int y = 14 + (i - pagina * 4) * 3;
                const Vacante* v = red.obtenerVacante(p.getIdVacante());
                ubicar(58, y);     cout << red.nombreDe(p.getIdUsuario());
                ubicar(58, y + 1); escribirColor(recortar((v != nullptr ? v->getTitulo() : string("")) + " - Postulo: " + p.getFecha(), 60), TEXTO_GRIS);
                if (i == seleccion) idElegido = p.getIdUsuario();
            }
            i++;
        }
        ubicar(55, 14 + (seleccion - pagina * 4) * 3); cout << flechaSeleccion();
        ubicar(55, 25); escribirColor("ENTER: ver perfil     ESC: volver", TEXTO_GRIS);

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < total - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) seleccion = (pagina - 1) * 4;
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) seleccion = (pagina + 1) * 4;
        else if (tecla == TECLA_ENTER && idElegido != -1) mostrarPerfil(red, idElegido, "PERFIL DEL CONTRATADO");
    }
}

// ---------- Buscar profesionales ----------

// Resultados de la busqueda por habilidad y nivel usando el indice AVL.
// ENTER permite abrir el perfil del profesional seleccionado.
void mostrarResultadosBusqueda(RedProfesional& red, Lista<Coincidencia>& resultados,
    const string& habilidad, int nivelRequerido) {
    int seleccion = 0;
    int pagina = 0;
    int total = (int)resultados.longitud();
    int paginas = total == 0 ? 1 : (total + 2) / 3;  // 3 por pagina

    while (true) {
        int enPagina = total - pagina * 3;
        if (enPagina > 3) enPagina = 3;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "RESULTADOS: " << total << " profesionales";
        if (paginas > 1) cout << "     Pagina " << pagina + 1 << " de " << paginas << "  (<- ->)";
        separadorConOrden("AVL por habilidad y nivel");
        ubicar(55, 13); cout << "Habilidad: " << recortar(habilidad, 25)
            << "   Nivel: " << RedProfesional::nombreNivel(nivelRequerido);

        if (total == 0) {
            ubicar(55, 16); cout << "No se encontraron profesionales con ese nivel";
            ubicar(55, 18); cout << "Prueba otra habilidad o nivel";
            while (leerTecla() != TECLA_ESC) {}
            return;
        }

        // Cada resultado ocupa 3 filas y deja una libre: filas 15, 19 y 23.
        int idsPagina[3] = { 0, 0, 0 };
        int i = 0;
        for (Coincidencia& c : resultados) {
            if (i >= pagina * 3 && i < pagina * 3 + 3) {
                int posicion = i - pagina * 3;
                int y = 15 + posicion * 3;
                idsPagina[posicion] = c.idUsuario;
                const Usuario* u = red.buscarUsuario(c.idUsuario);
                if (u != nullptr) {
                    ubicar(58, y);     cout << recortar(u->getNombreCompleto(), 42);
                    ubicar(60, y + 1); cout << recortar(valorOVacio(u->getTitular()) + " - " + valorOVacio(u->getUbicacion()), 58);
                    ubicar(60, y + 2); cout << "Habilidades: " << recortar(valorOVacio(textoHabilidades(red, c.idUsuario)), 43);
                }
            }
            i++;
        }
        ubicar(55, 15 + seleccion * 3); cout << flechaSeleccion();
        ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: ver perfil     ESC: volver a buscar" << COLOR_NORMAL;

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
        else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
        else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
        else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
        else if (tecla == TECLA_ENTER && enPagina > 0)
            mostrarPerfil(red, idsPagina[seleccion], "PERFIL DEL PROFESIONAL");
    }
}

// RF15: pide una habilidad y elige el nivel con flechas (Basico, Intermedio,
// Avanzado, Experto). La busqueda se realiza mediante el indice AVL.
void seccionBuscarProfesionales(RedProfesional& red) {
    string niveles[4] = { "Basico", "Intermedio", "Avanzado", "Experto" };
    string habilidad;
    int nivel = 0;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "BUSCAR PROFESIONALES POR HABILIDAD";
        separador();
        ubicar(55, 14); cout << "Habilidad exacta:";
        ubicar(55, 16); cout << "Nivel requerido:";
        ubicar(74, 17); escribirColor("<- -> para cambiar, ENTER para buscar", TEXTO_GRIS);

        if (!leerCampoEn(74, 14, RedProfesional::MAX_HABILIDAD, habilidad)) return;
        if (!elegirOpcionEn(74, 16, niveles, 4, nivel)) return;

        int totalPalabras = 0;
        Lista<Coincidencia> resultados = red.buscarProfesionales(habilidad, nivel + 1, totalPalabras);
        mostrarResultadosBusqueda(red, resultados, habilidad, nivel + 1);
    }
}

// ---------- Candidatos de la zona ----------

void seccionCandidatosZona(RedProfesional& red, int idSesion) {
    const Empresa* empresa = red.obtenerEmpresa(idSesion);
    if (empresa == nullptr) return;
    Lista<int> candidatos = red.candidatosDeLaZona(idSesion);
    int total = (int)candidatos.longitud();
    const int porPagina = 8;
    int paginas = total == 0 ? 1 : (total + porPagina - 1) / porPagina;
    int pagina = 0;
    int seleccion = 0;

    while (true) {
        int enPagina = total - pagina * porPagina;
        if (enPagina > porPagina) enPagina = porPagina;
        if (seleccion >= enPagina) seleccion = enPagina > 0 ? enPagina - 1 : 0;

        limpiarZonaContenido();
        ubicarTitulo(); cout << "CANDIDATOS DE LA ZONA (" << total << ")";
        if (paginas > 1) cout << "   Pagina " << pagina + 1 << " de " << paginas << " (<- ->)";
        separadorConOrden("Grafo: " + valorOVacio(empresa->getUbicacion()) + " y distritos colindantes");

        if (total == 0) {
            ubicar(55, 15); cout << "No hay profesionales en tu distrito ni en los colindantes";
            ubicar(55, 25); cout << TEXTO_GRIS << "ESC: volver" << COLOR_NORMAL;
        }
        else {
            int idsPagina[porPagina] = { 0 };
            int i = 0;
            for (int& idUsuario : candidatos) {
                if (i >= pagina * porPagina && i < pagina * porPagina + porPagina) {
                    int posicion = i - pagina * porPagina;
                    int y = 14 + posicion;
                    idsPagina[posicion] = idUsuario;
                    const Usuario* usuario = red.buscarUsuario(idUsuario);
                    if (usuario != nullptr) {
                        ubicar(58, y); cout << recortar(usuario->getNombreCompleto(), 26);
                        ubicar(86, y); cout << recortar(usuario->getUbicacion(), 18);
                        ubicar(106, y);
                        if (red.mismoDistritoQueEmpresa(idUsuario, idSesion)) cout << "Tu distrito";
                        else cout << "Colindante";
                    }
                }
                i++;
            }
            ubicar(55, 14 + seleccion); cout << flechaSeleccion();
            ubicar(55, 25); cout << TEXTO_GRIS << "ENTER: ver perfil     ESC: volver" << COLOR_NORMAL;

            int tecla = leerTecla();
            if (tecla == TECLA_ESC) return;
            else if (tecla == TECLA_ARRIBA && seleccion > 0) seleccion--;
            else if (tecla == TECLA_ABAJO && seleccion < enPagina - 1) seleccion++;
            else if (tecla == TECLA_IZQUIERDA && pagina > 0) { pagina--; seleccion = 0; }
            else if (tecla == TECLA_DERECHA && pagina < paginas - 1) { pagina++; seleccion = 0; }
            else if (tecla == TECLA_ENTER) mostrarPerfil(red, idsPagina[seleccion], "PERFIL DEL PROFESIONAL");
            continue;
        }
        if (leerTecla() == TECLA_ESC) return;
    }
}

// ---------- Ver mi empresa ----------

// Cambia el sector y el distrito. Un campo vacio mantiene el dato actual.
// El distrito se valida con el mapa de distritos (grafo), porque de el dependen
// las distancias de las vacantes y los candidatos de la zona.
void formularioEditarEmpresa(RedProfesional& red, int idSesion) {
    const Empresa* empresa = red.obtenerEmpresa(idSesion);
    if (empresa == nullptr) return;
    string sector, distrito;
    while (true) {
        limpiarZonaContenido();
        ubicarTitulo(); cout << "EDITAR MI EMPRESA";
        separador();
        ubicar(55, 14); cout << "Sector actual:";    ubicar(73, 14); escribirColor(valorOVacio(empresa->getSector()), TEXTO_GRIS);
        ubicar(55, 15); cout << "Nuevo sector:";
        ubicar(55, 17); cout << "Distrito actual:";  ubicar(73, 17); escribirColor(valorOVacio(empresa->getUbicacion()), TEXTO_GRIS);
        ubicar(55, 18); cout << "Nuevo distrito:";
        ubicar(55, 20); escribirColor("Deja un campo vacio para mantener el dato actual.", TEXTO_GRIS);

        if (!leerCampoEn(73, 15, RedProfesional::MAX_SECTOR, sector)) return;
        if (!leerCampoEn(73, 18, RedProfesional::MAX_UBICACION, distrito)) return;
        if (sector == "") sector = empresa->getSector();
        if (distrito == "") distrito = empresa->getUbicacion();

        if (red.actualizarEmpresa(idSesion, sector, distrito)) {
            GestorArchivos::guardarTodo(red);
            ubicar(55, 22); escribirColor("Datos actualizados.", TEXTO_VERDE);
            ubicar(55, 23); cout << "ENTER: continuar";
            esperarEnter();
            return;
        }
        if (!mostrarErrorZona(red.getUltimoError())) return;
    }
}

void seccionMiEmpresa(RedProfesional& red, int idSesion) {
    while (true) {
        const Empresa* empresa = red.obtenerEmpresa(idSesion);
        if (empresa == nullptr) return;

        int activas = 0, canceladas = 0, conPendientes = 0;
        red.paraCadaVacanteDe(idSesion, [&activas, &canceladas](const Vacante& v) {
            if (v.estaActiva()) activas++;
            else canceladas++;
            });

        limpiarZonaContenido();
        ubicarTitulo(); cout << "MI EMPRESA";
        separador();
        ubicar(55, 14); cout << "Nombre:";    ubicar(67, 14); cout << empresa->getNombre();
        ubicar(55, 15); cout << "Sector:";    ubicar(67, 15); cout << valorOVacio(empresa->getSector());
        ubicar(55, 16); cout << "Distrito:";  ubicar(67, 16); cout << valorOVacio(empresa->getUbicacion());
        ubicar(55, 17); cout << "Correo:";    ubicar(67, 17); cout << empresa->getCorreo();
        ubicar(55, 18); cout << "ID:";        ubicar(67, 18); cout << empresa->getId();
        ubicar(55, 20); cout << "Vacantes activas: " << activas << "     Canceladas: " << canceladas;
        ubicar(55, 21); cout << "Por revisar: " << contarPorRevisar(red, idSesion, conPendientes)
            << "     Contrataciones: " << contarContrataciones(red, idSesion);
        ubicar(55, 25); escribirColor("E: editar sector y distrito     ESC: volver", TEXTO_GRIS);

        int tecla = leerTecla();
        if (tecla == TECLA_ESC) return;
        if (tecla == 'e' || tecla == 'E') formularioEditarEmpresa(red, idSesion);
    }
}

// ---------- Menu de empresa ----------

// Textos del menu lateral de empresa. La primera opcion se actualiza con la
// cantidad de postulantes por revisar cada vez que se dibuja el menu.
string opcionesEmpresa[8] = {
    "Revisar postulantes", "Mis vacantes", "Publicar vacante", "Mis contrataciones",
    "Buscar profesionales", "Candidatos de la zona", "Ver mi empresa", "Cerrar sesion"
};

// 0 a 6 van de la fila 12 a la 18; Cerrar sesion (7) va en la 20.
int filaOpcionEmpresa(int opcion) {
    if (opcion == 7) return 20;
    return 12 + opcion;
}

void dibujarOpcionesEmpresa() {
    dibujarPanelMenu();
    for (int i = 0; i < 8; i++) {
        ubicar(5, filaOpcionEmpresa(i)); cout << opcionesEmpresa[i];
    }
}

void abrirSeccionEmpresa(RedProfesional& red, int idSesion, int opcion) {
    switch (opcion) {
    case 0: seccionRevisarPostulantes(red, idSesion); break;
    case 1: seccionMisVacantes(red, idSesion); break;
    case 2: formularioVacante(red, idSesion); break;
    case 3: seccionMisContrataciones(red, idSesion); break;
    case 4: seccionBuscarProfesionales(red); break;
    case 5: seccionCandidatosZona(red, idSesion); break;
    case 6: seccionMiEmpresa(red, idSesion); break;
    default: break;
    }
}

void menuEmpresa(RedProfesional& red, int idSesion) {
    int opcion = 0;
    while (true) {
        int conPendientes = 0;
        opcionesEmpresa[0] = "Revisar postulantes (" + std::to_string(contarPorRevisar(red, idSesion, conPendientes)) + ")";

        limpiarPantalla();
        dibujarLogoPequeno();
        dibujarEncabezadoEmpresa(red, idSesion);
        dibujarRuta("");
        dibujarOpcionesEmpresa();
        dibujarPanelEmpresa(red, idSesion);
        dibujarPie();

        while (true) {
            dibujarOpcionMenu(filaOpcionEmpresa(opcion), opcionesEmpresa[opcion], true);

            int tecla = leerTecla();
            if (tecla == TECLA_ENTER) break;

            int anterior = opcion;
            if (tecla == TECLA_ARRIBA && opcion > 0) opcion--;
            else if (tecla == TECLA_ABAJO && opcion < 7) opcion++;

            if (opcion != anterior) {
                dibujarOpcionMenu(filaOpcionEmpresa(anterior), opcionesEmpresa[anterior], false);
            }
        }

        if (opcion == 7) return;    // Cerrar sesion
        dibujarRuta(opcion == 0 ? "Revisar postulantes" : opcionesEmpresa[opcion]);
        abrirSeccionEmpresa(red, idSesion, opcion);
    }
}

// ======================= Punto de entrada =======================

// Se llama desde Main despues del login. Al volver, se regresa al inicio de todo.
void mostrarMenu(RedProfesional& red, int idSesion, bool esEmpresa) {
    if (esEmpresa) menuEmpresa(red, idSesion);
    else menuIndividuo(red, idSesion);
}
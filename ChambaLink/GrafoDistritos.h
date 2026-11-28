#pragma once
#include <string>
#include "Lista.h"
#include "Grafo.h"

const int TOTAL_DISTRITOS = 50;

class GrafoDistritos {
private:
    CGrafo<int>* mapa;
    std::string nombres[TOTAL_DISTRITOS];

    void agregarArista(int a, int b, int metros) {
        int posicion = mapa->AgregarArco(a, b);
        mapa->ModificarArco(a, posicion, metros);
        posicion = mapa->AgregarArco(b, a);
        mapa->ModificarArco(b, posicion, metros);
    }

    std::string aMinusculas(std::string texto) const {
        for (int i = 0; i < (int)texto.length(); i++)
            if (texto[i] >= 'A' && texto[i] <= 'Z') texto[i] = texto[i] - 'A' + 'a';
        return texto;
    }

public:
    GrafoDistritos() {
        mapa = new CGrafo<int>();
        nombres[0] = "Ancon";
        nombres[1] = "Ate";
        nombres[2] = "Barranco";
        nombres[3] = "Brena";
        nombres[4] = "Carabayllo";
        nombres[5] = "Chaclacayo";
        nombres[6] = "Chorrillos";
        nombres[7] = "Cieneguilla";
        nombres[8] = "Comas";
        nombres[9] = "El Agustino";
        nombres[10] = "Independencia";
        nombres[11] = "Jesus Maria";
        nombres[12] = "La Molina";
        nombres[13] = "La Victoria";
        nombres[14] = "Lima";
        nombres[15] = "Lince";
        nombres[16] = "Los Olivos";
        nombres[17] = "Lurigancho";
        nombres[18] = "Lurin";
        nombres[19] = "Magdalena del Mar";
        nombres[20] = "Miraflores";
        nombres[21] = "Pachacamac";
        nombres[22] = "Pucusana";
        nombres[23] = "Pueblo Libre";
        nombres[24] = "Puente Piedra";
        nombres[25] = "Punta Hermosa";
        nombres[26] = "Punta Negra";
        nombres[27] = "Rimac";
        nombres[28] = "San Bartolo";
        nombres[29] = "San Borja";
        nombres[30] = "San Isidro";
        nombres[31] = "San Juan de Lurigancho";
        nombres[32] = "San Juan de Miraflores";
        nombres[33] = "San Luis";
        nombres[34] = "San Martin de Porres";
        nombres[35] = "San Miguel";
        nombres[36] = "Santa Anita";
        nombres[37] = "Santa Maria del Mar";
        nombres[38] = "Santa Rosa";
        nombres[39] = "Santiago de Surco";
        nombres[40] = "Surquillo";
        nombres[41] = "Villa El Salvador";
        nombres[42] = "Villa Maria del Triunfo";
        nombres[43] = "Callao";
        nombres[44] = "Bellavista";
        nombres[45] = "Carmen de la Legua";
        nombres[46] = "La Perla";
        nombres[47] = "La Punta";
        nombres[48] = "Mi Peru";
        nombres[49] = "Ventanilla";

        for (int i = 0; i < TOTAL_DISTRITOS; i++)
            mapa->AgregarVertice(i);

        agregarArista(43, 49, 19500); // Callao - Ventanilla, 19.5 km
        agregarArista(43, 44, 2600); // Callao - Bellavista, 2.6 km
        agregarArista(43, 45, 4100); // Callao - Carmen de la Legua, 4.1 km
        agregarArista(43, 46, 2300); // Callao - La Perla, 2.3 km
        agregarArista(43, 47, 4400); // Callao - La Punta, 4.4 km
        agregarArista(43, 34, 7500); // Callao - San Martin de Porres, 7.5 km
        agregarArista(44, 46, 1300); // Bellavista - La Perla, 1.3 km
        agregarArista(44, 45, 2800); // Bellavista - Carmen de la Legua, 2.8 km
        agregarArista(44, 35, 2700); // Bellavista - San Miguel, 2.7 km
        agregarArista(45, 14, 5400); // Carmen de la Legua - Lima, 5.4 km
        agregarArista(45, 34, 4200); // Carmen de la Legua - San Martin de Porres, 4.2 km
        agregarArista(46, 35, 3400); // La Perla - San Miguel, 3.4 km
        agregarArista(49, 48, 2400); // Ventanilla - Mi Peru, 2.4 km
        agregarArista(49, 24, 6100); // Ventanilla - Puente Piedra, 6.1 km
        agregarArista(49, 38, 8700); // Ventanilla - Santa Rosa, 8.7 km
        agregarArista(14, 27, 2000); // Lima - Rimac, 2.0 km
        agregarArista(14, 34, 5300); // Lima - San Martin de Porres, 5.3 km
        agregarArista(14, 3, 1700); // Lima - Brena, 1.7 km
        agregarArista(14, 11, 3500); // Lima - Jesus Maria, 3.5 km
        agregarArista(14, 23, 4000); // Lima - Pueblo Libre, 4.0 km
        agregarArista(14, 35, 6200); // Lima - San Miguel, 6.2 km
        agregarArista(14, 13, 3700); // Lima - La Victoria, 3.7 km
        agregarArista(14, 9, 5200); // Lima - El Agustino, 5.2 km
        agregarArista(14, 15, 4400); // Lima - Lince, 4.4 km
        agregarArista(3, 11, 2100); // Brena - Jesus Maria, 2.1 km
        agregarArista(3, 23, 2400); // Brena - Pueblo Libre, 2.4 km
        agregarArista(11, 23, 1600); // Jesus Maria - Pueblo Libre, 1.6 km
        agregarArista(11, 19, 2700); // Jesus Maria - Magdalena del Mar, 2.7 km
        agregarArista(11, 30, 2800); // Jesus Maria - San Isidro, 2.8 km
        agregarArista(11, 15, 1900); // Jesus Maria - Lince, 1.9 km
        agregarArista(15, 30, 1400); // Lince - San Isidro, 1.4 km
        agregarArista(15, 13, 2300); // Lince - La Victoria, 2.3 km
        agregarArista(13, 30, 3500); // La Victoria - San Isidro, 3.5 km
        agregarArista(13, 29, 4300); // La Victoria - San Borja, 4.3 km
        agregarArista(13, 33, 2800); // La Victoria - San Luis, 2.8 km
        agregarArista(13, 9, 3900); // La Victoria - El Agustino, 3.9 km
        agregarArista(27, 34, 4900); // Rimac - San Martin de Porres, 4.9 km
        agregarArista(27, 10, 4700); // Rimac - Independencia, 4.7 km
        agregarArista(27, 31, 6300); // Rimac - San Juan de Lurigancho, 6.3 km
        agregarArista(27, 9, 4700); // Rimac - El Agustino, 4.7 km
        agregarArista(9, 33, 3400); // El Agustino - San Luis, 3.4 km
        agregarArista(9, 1, 8500); // El Agustino - Ate, 8.5 km
        agregarArista(9, 36, 2700); // El Agustino - Santa Anita, 2.7 km
        agregarArista(9, 31, 6700); // El Agustino - San Juan de Lurigancho, 6.7 km
        agregarArista(33, 1, 9900); // San Luis - Ate, 9.9 km
        agregarArista(33, 29, 2700); // San Luis - San Borja, 2.7 km
        agregarArista(23, 19, 1900); // Pueblo Libre - Magdalena del Mar, 1.9 km
        agregarArista(23, 35, 2700); // Pueblo Libre - San Miguel, 2.7 km
        agregarArista(19, 30, 3900); // Magdalena del Mar - San Isidro, 3.9 km
        agregarArista(19, 35, 2700); // Magdalena del Mar - San Miguel, 2.7 km
        agregarArista(30, 29, 4400); // San Isidro - San Borja, 4.4 km
        agregarArista(30, 40, 3200); // San Isidro - Surquillo, 3.2 km
        agregarArista(30, 20, 2500); // San Isidro - Miraflores, 2.5 km
        agregarArista(20, 40, 2300); // Miraflores - Surquillo, 2.3 km
        agregarArista(20, 39, 4900); // Miraflores - Santiago de Surco, 4.9 km
        agregarArista(20, 2, 3000); // Miraflores - Barranco, 3.0 km
        agregarArista(40, 29, 2200); // Surquillo - San Borja, 2.2 km
        agregarArista(40, 39, 3700); // Surquillo - Santiago de Surco, 3.7 km
        agregarArista(29, 39, 4500); // San Borja - Santiago de Surco, 4.5 km
        agregarArista(2, 39, 3300); // Barranco - Santiago de Surco, 3.3 km
        agregarArista(2, 6, 2800); // Barranco - Chorrillos, 2.8 km
        agregarArista(39, 6, 4300); // Santiago de Surco - Chorrillos, 4.3 km
        agregarArista(39, 32, 3100); // Santiago de Surco - San Juan de Miraflores, 3.1 km
        agregarArista(39, 12, 8600); // Santiago de Surco - La Molina, 8.6 km
        agregarArista(39, 1, 14900); // Santiago de Surco - Ate, 14.9 km
        agregarArista(6, 32, 5000); // Chorrillos - San Juan de Miraflores, 5.0 km
        agregarArista(6, 41, 9300); // Chorrillos - Villa El Salvador, 9.3 km
        agregarArista(12, 1, 6900); // La Molina - Ate, 6.9 km
        agregarArista(12, 7, 14800); // La Molina - Cieneguilla, 14.8 km
        agregarArista(12, 21, 18100); // La Molina - Pachacamac, 18.1 km
        agregarArista(12, 42, 8300); // La Molina - Villa Maria del Triunfo, 8.3 km
        agregarArista(1, 36, 5900); // Ate - Santa Anita, 5.9 km
        agregarArista(1, 5, 17800); // Ate - Chaclacayo, 17.8 km
        agregarArista(1, 17, 25900); // Ate - Lurigancho, 25.9 km
        agregarArista(1, 7, 15500); // Ate - Cieneguilla, 15.5 km
        agregarArista(31, 17, 33100); // San Juan de Lurigancho - Lurigancho, 33.1 km
        agregarArista(31, 10, 5500); // San Juan de Lurigancho - Independencia, 5.5 km
        agregarArista(31, 8, 7800); // San Juan de Lurigancho - Comas, 7.8 km
        agregarArista(17, 5, 8400); // Lurigancho - Chaclacayo, 8.4 km
        agregarArista(17, 4, 36900); // Lurigancho - Carabayllo, 36.9 km
        agregarArista(5, 7, 14400); // Chaclacayo - Cieneguilla, 14.4 km
        agregarArista(7, 21, 15900); // Cieneguilla - Pachacamac, 15.9 km
        agregarArista(10, 34, 3500); // Independencia - San Martin de Porres, 3.5 km
        agregarArista(10, 16, 3100); // Independencia - Los Olivos, 3.1 km
        agregarArista(10, 8, 6100); // Independencia - Comas, 6.1 km
        agregarArista(34, 16, 4500); // San Martin de Porres - Los Olivos, 4.5 km
        agregarArista(16, 8, 4500); // Los Olivos - Comas, 4.5 km
        agregarArista(16, 24, 11700); // Los Olivos - Puente Piedra, 11.7 km
        agregarArista(8, 24, 8200); // Comas - Puente Piedra, 8.2 km
        agregarArista(8, 4, 8600); // Comas - Carabayllo, 8.6 km
        agregarArista(4, 24, 4900); // Carabayllo - Puente Piedra, 4.9 km
        agregarArista(24, 38, 11900); // Puente Piedra - Santa Rosa, 11.9 km
        agregarArista(24, 0, 14800); // Puente Piedra - Ancon, 14.8 km
        agregarArista(38, 0, 3900); // Santa Rosa - Ancon, 3.9 km
        agregarArista(32, 41, 6400); // San Juan de Miraflores - Villa El Salvador, 6.4 km
        agregarArista(32, 42, 3800); // San Juan de Miraflores - Villa Maria del Triunfo, 3.8 km
        agregarArista(42, 41, 5600); // Villa Maria del Triunfo - Villa El Salvador, 5.6 km
        agregarArista(42, 21, 11300); // Villa Maria del Triunfo - Pachacamac, 11.3 km
        agregarArista(41, 18, 10500); // Villa El Salvador - Lurin, 10.5 km
        agregarArista(41, 21, 9000); // Villa El Salvador - Pachacamac, 9.0 km
        agregarArista(21, 18, 5100); // Pachacamac - Lurin, 5.1 km
        agregarArista(21, 25, 12300); // Pachacamac - Punta Hermosa, 12.3 km
        agregarArista(18, 25, 8300); // Lurin - Punta Hermosa, 8.3 km
        agregarArista(25, 26, 4700); // Punta Hermosa - Punta Negra, 4.7 km
        agregarArista(26, 28, 3200); // Punta Negra - San Bartolo, 3.2 km
        agregarArista(28, 37, 2300); // San Bartolo - Santa Maria del Mar, 2.3 km
        agregarArista(37, 22, 8100); // Santa Maria del Mar - Pucusana, 8.1 km
    }

    ~GrafoDistritos() {
        delete mapa;
    }

    int cantidad() const { return mapa->CantidadVertices(); }

    std::string nombre(int indice) const {
        return nombres[indice];
    }

    int indiceDistrito(std::string texto) const {
        texto = aMinusculas(texto);
        if (texto == "surco") texto = "santiago de surco";
        else if (texto == "sjl") texto = "san juan de lurigancho";
        else if (texto == "sjm") texto = "san juan de miraflores";
        else if (texto == "smp") texto = "san martin de porres";
        else if (texto == "ves") texto = "villa el salvador";
        else if (texto == "vmt") texto = "villa maria del triunfo";
        else if (texto == "magdalena") texto = "magdalena del mar";
        else if (texto == "chosica") texto = "lurigancho";
        else if (texto == "cercado" || texto == "cercado de lima" || texto == "lima cercado") texto = "lima";
        else if (texto == "carmen de la legua reynoso") texto = "carmen de la legua";

        for (int i = 0; i < mapa->CantidadVertices(); i++)
            if (aMinusculas(nombres[i]) == texto) return i;
        return -1;
    }

    bool colindan(int a, int b) const {
        for (int j = 0; j < mapa->CantidadArcos(a); j++)
            if (mapa->ObtenerVerticeLlegada(a, j) == b) return true;
        return false;
    }

    Lista<int> vecinos(int indice) const {
        Lista<int> resultado;
        for (int j = 0; j < mapa->CantidadArcos(indice); j++)
            resultado.agregaFinal(mapa->ObtenerVerticeLlegada(indice, j));
        return resultado;
    }

    // Distritos a maxSaltos o menos del origen, del mas cercano al mas lejano en saltos. O(V + E)
    Lista<int> distritosHastaSaltos(int origen, int maxSaltos) const {
        Lista<int> resultado;
        int saltos[TOTAL_DISTRITOS];
        mapa->bfs(origen, saltos);
        for (int s = 0; s <= maxSaltos; s++)
            for (int i = 0; i < TOTAL_DISTRITOS; i++)
                if (saltos[i] == s) resultado.agregaFinal(i);
        return resultado;
    }

    // metros[i] = distancia minima del origen al distrito i, -1 si no se llega. O(V^2 + E)
    void distanciasDesde(int origen, int metros[]) const {
        int anterior[TOTAL_DISTRITOS];
        mapa->dijkstra(origen, metros, anterior);
    }

    // Distritos del camino mas corto entre origen y destino. O(V^2 + E)
    Lista<int> ruta(int origen, int destino) const {
        return mapa->caminoMinimo(origen, destino);
    }
};
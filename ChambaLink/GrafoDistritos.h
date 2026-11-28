#pragma once
#include <string>
#include "Lista.h"
#include "Grafo.h"

const int TOTAL_DISTRITOS = 50;

class GrafoDistritos {
private:
    CGrafo<int>* mapa;
    std::string nombres[TOTAL_DISTRITOS];

    void agregarArista(int a, int b) {
        mapa->AgregarArco(a, b);
        mapa->AgregarArco(b, a);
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

        agregarArista(43, 49);   // Callao - Ventanilla
        agregarArista(43, 44);   // Callao - Bellavista
        agregarArista(43, 45);   // Callao - Carmen de la Legua
        agregarArista(43, 46);   // Callao - La Perla
        agregarArista(43, 47);   // Callao - La Punta
        agregarArista(43, 34);   // Callao - San Martin de Porres
        agregarArista(44, 46);   // Bellavista - La Perla
        agregarArista(44, 45);   // Bellavista - Carmen de la Legua
        agregarArista(44, 35);   // Bellavista - San Miguel
        agregarArista(45, 14);   // Carmen de la Legua - Lima
        agregarArista(45, 34);   // Carmen de la Legua - San Martin de Porres
        agregarArista(46, 35);   // La Perla - San Miguel
        agregarArista(49, 48);   // Ventanilla - Mi Peru
        agregarArista(49, 24);   // Ventanilla - Puente Piedra
        agregarArista(49, 38);   // Ventanilla - Santa Rosa
        agregarArista(14, 27);   // Lima - Rimac
        agregarArista(14, 34);   // Lima - San Martin de Porres
        agregarArista(14, 3);   // Lima - Brena
        agregarArista(14, 11);   // Lima - Jesus Maria
        agregarArista(14, 23);   // Lima - Pueblo Libre
        agregarArista(14, 35);   // Lima - San Miguel
        agregarArista(14, 13);   // Lima - La Victoria
        agregarArista(14, 9);   // Lima - El Agustino
        agregarArista(14, 15);   // Lima - Lince
        agregarArista(3, 11);   // Brena - Jesus Maria
        agregarArista(3, 23);   // Brena - Pueblo Libre
        agregarArista(11, 23);   // Jesus Maria - Pueblo Libre
        agregarArista(11, 19);   // Jesus Maria - Magdalena del Mar
        agregarArista(11, 30);   // Jesus Maria - San Isidro
        agregarArista(11, 15);   // Jesus Maria - Lince
        agregarArista(15, 30);   // Lince - San Isidro
        agregarArista(15, 13);   // Lince - La Victoria
        agregarArista(13, 30);   // La Victoria - San Isidro
        agregarArista(13, 29);   // La Victoria - San Borja
        agregarArista(13, 33);   // La Victoria - San Luis
        agregarArista(13, 9);   // La Victoria - El Agustino
        agregarArista(27, 34);   // Rimac - San Martin de Porres
        agregarArista(27, 10);   // Rimac - Independencia
        agregarArista(27, 31);   // Rimac - San Juan de Lurigancho
        agregarArista(27, 9);   // Rimac - El Agustino
        agregarArista(9, 33);   // El Agustino - San Luis
        agregarArista(9, 1);   // El Agustino - Ate
        agregarArista(9, 36);   // El Agustino - Santa Anita
        agregarArista(9, 31);   // El Agustino - San Juan de Lurigancho
        agregarArista(33, 1);   // San Luis - Ate
        agregarArista(33, 29);   // San Luis - San Borja
        agregarArista(23, 19);   // Pueblo Libre - Magdalena del Mar
        agregarArista(23, 35);   // Pueblo Libre - San Miguel
        agregarArista(19, 30);   // Magdalena del Mar - San Isidro
        agregarArista(19, 35);   // Magdalena del Mar - San Miguel
        agregarArista(30, 29);   // San Isidro - San Borja
        agregarArista(30, 40);   // San Isidro - Surquillo
        agregarArista(30, 20);   // San Isidro - Miraflores
        agregarArista(20, 40);   // Miraflores - Surquillo
        agregarArista(20, 39);   // Miraflores - Santiago de Surco
        agregarArista(20, 2);   // Miraflores - Barranco
        agregarArista(40, 29);   // Surquillo - San Borja
        agregarArista(40, 39);   // Surquillo - Santiago de Surco
        agregarArista(29, 39);   // San Borja - Santiago de Surco
        agregarArista(2, 39);   // Barranco - Santiago de Surco
        agregarArista(2, 6);   // Barranco - Chorrillos
        agregarArista(39, 6);   // Santiago de Surco - Chorrillos
        agregarArista(39, 32);   // Santiago de Surco - San Juan de Miraflores
        agregarArista(39, 12);   // Santiago de Surco - La Molina
        agregarArista(39, 1);   // Santiago de Surco - Ate
        agregarArista(6, 32);   // Chorrillos - San Juan de Miraflores
        agregarArista(6, 41);   // Chorrillos - Villa El Salvador
        agregarArista(12, 1);   // La Molina - Ate
        agregarArista(12, 7);   // La Molina - Cieneguilla
        agregarArista(12, 21);   // La Molina - Pachacamac
        agregarArista(12, 42);   // La Molina - Villa Maria del Triunfo
        agregarArista(1, 36);   // Ate - Santa Anita
        agregarArista(1, 5);   // Ate - Chaclacayo
        agregarArista(1, 17);   // Ate - Lurigancho
        agregarArista(1, 7);   // Ate - Cieneguilla
        agregarArista(31, 17);   // San Juan de Lurigancho - Lurigancho
        agregarArista(31, 10);   // San Juan de Lurigancho - Independencia
        agregarArista(31, 8);   // San Juan de Lurigancho - Comas
        agregarArista(17, 5);   // Lurigancho - Chaclacayo
        agregarArista(17, 4);   // Lurigancho - Carabayllo
        agregarArista(5, 7);   // Chaclacayo - Cieneguilla
        agregarArista(7, 21);   // Cieneguilla - Pachacamac
        agregarArista(10, 34);   // Independencia - San Martin de Porres
        agregarArista(10, 16);   // Independencia - Los Olivos
        agregarArista(10, 8);   // Independencia - Comas
        agregarArista(34, 16);   // San Martin de Porres - Los Olivos
        agregarArista(16, 8);   // Los Olivos - Comas
        agregarArista(16, 24);   // Los Olivos - Puente Piedra
        agregarArista(8, 24);   // Comas - Puente Piedra
        agregarArista(8, 4);   // Comas - Carabayllo
        agregarArista(4, 24);   // Carabayllo - Puente Piedra
        agregarArista(24, 38);   // Puente Piedra - Santa Rosa
        agregarArista(24, 0);   // Puente Piedra - Ancon
        agregarArista(38, 0);   // Santa Rosa - Ancon
        agregarArista(32, 41);   // San Juan de Miraflores - Villa El Salvador
        agregarArista(32, 42);   // San Juan de Miraflores - Villa Maria del Triunfo
        agregarArista(42, 41);   // Villa Maria del Triunfo - Villa El Salvador
        agregarArista(42, 21);   // Villa Maria del Triunfo - Pachacamac
        agregarArista(41, 18);   // Villa El Salvador - Lurin
        agregarArista(41, 21);   // Villa El Salvador - Pachacamac
        agregarArista(21, 18);   // Pachacamac - Lurin
        agregarArista(21, 25);   // Pachacamac - Punta Hermosa
        agregarArista(18, 25);   // Lurin - Punta Hermosa
        agregarArista(25, 26);   // Punta Hermosa - Punta Negra
        agregarArista(26, 28);   // Punta Negra - San Bartolo
        agregarArista(28, 37);   // San Bartolo - Santa Maria del Mar
        agregarArista(37, 22);   // Santa Maria del Mar - Pucusana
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
};
#pragma once
#include "Lista.h"
#include "Cola.h"
#include "Pila.h"

// Basado en la plantilla CGrafo vista en clase (EDA 1ACC0264, semana 13).
// Cambios del grupo: Lista propia en lugar de vector, destructor, peso en
// cada arco y los metodos bfs, dijkstra y caminoMinimo.

template<class T, T vacio = -1>
class CGrafo {
private:
	class CArco {
	public:
		T info;
		int v; //indice del vertice de llegada
		CArco(int vLlegada) {
			info = vacio;
			v = vLlegada;
		}
	};

	class CVertice {
	public:
		T info;
		Lista<CArco*>* ady; //Lista de Adyacencia

		CVertice() {
			info = vacio;
			ady = new Lista<CArco*>();
		}
		~CVertice() {
			ady->paraCada([](CArco* const& arc) { delete arc; });
			delete ady;
		}
	};
	//Lista de vertices
	CVertice** vertices;
	int cantidad;
	int capacidad;

public:
	CGrafo() {
		capacidad = 10;
		cantidad = 0;
		vertices = new CVertice * [capacidad];
	}

	~CGrafo() {
		for (int i = 0; i < cantidad; i++) delete vertices[i];
		delete[] vertices;
	}

	//Operaciones del Grafo
	int AgregarVertice(T info) {
		if (cantidad == capacidad) {
			capacidad = capacidad * 2;
			CVertice** nuevo = new CVertice * [capacidad];
			for (int i = 0; i < cantidad; i++) nuevo[i] = vertices[i];
			delete[] vertices;
			vertices = nuevo;
		}
		CVertice* vert = new CVertice();
		vert->info = info;
		vertices[cantidad] = vert;
		cantidad++;
		return cantidad - 1;
	}

	int CantidadVertices() {
		return cantidad;
	}

	T ObtenerVertice(int v) {
		return vertices[v]->info;
	}

	void ModificarVertice(int v, T info) {
		vertices[v]->info = info;
	}

	//Operaciones del Arco
	int AgregarArco(int v, int vLlegada) {
		CVertice* vert = vertices[v];
		//Crear el objeto Arco
		CArco* arc = new CArco(vLlegada);
		vert->ady->agregaFinal(arc);
		return vert->ady->longitud() - 1;
	}

	int CantidadArcos(int v) {
		return vertices[v]->ady->longitud();
	}

	T ObtenerArco(int v, int apos) {
		CVertice* vert = vertices[v];
		return vert->ady->obtenerPos(apos)->info;
	}

	void ModificarArco(int v, int apos, T info) {
		CVertice* vert = vertices[v];
		vert->ady->obtenerPos(apos)->info = info;
	}

	int ObtenerVerticeLlegada(int v, int apos) {
		CVertice* vert = vertices[v];
		return vert->ady->obtenerPos(apos)->v; //indice del vertice de llegada
	}

	//Recorrido en anchura: saltos[i] = arcos desde el origen hasta i, -1 si no se llega
	void bfs(int origen, int saltos[]) {
		for (int i = 0; i < cantidad; i++) saltos[i] = -1;
		if (origen < 0 || origen >= cantidad) return;

		Cola<int> cola;
		saltos[origen] = 0;
		cola.encolar(origen);
		while (!cola.esVacia()) {
			int actual = cola.desencolar();
			vertices[actual]->ady->paraCada([&](CArco* const& arc) {
				if (saltos[arc->v] == -1) {
					saltos[arc->v] = saltos[actual] + 1;
					cola.encolar(arc->v);
				}
				});
		}
	}

	//Distancia minima desde el origen usando el peso de los arcos; -1 si no se llega
	//anterior[i] = vertice desde el que se llego a i, -1 si ninguno
	void dijkstra(int origen, T distancia[], int anterior[]) {
		bool* visitado = new bool[cantidad];
		for (int i = 0; i < cantidad; i++) {
			distancia[i] = -1;
			anterior[i] = -1;
			visitado[i] = false;
		}
		if (origen >= 0 && origen < cantidad) distancia[origen] = 0;

		for (int paso = 0; paso < cantidad; paso++) {
			int actual = -1;
			for (int i = 0; i < cantidad; i++)
				if (!visitado[i] && distancia[i] != -1 && (actual == -1 || distancia[i] < distancia[actual]))
					actual = i;
			if (actual == -1) break;
			visitado[actual] = true;

			vertices[actual]->ady->paraCada([&](CArco* const& arc) {
				T nueva = distancia[actual] + arc->info;
				if (!visitado[arc->v] && (distancia[arc->v] == -1 || nueva < distancia[arc->v])) {
					distancia[arc->v] = nueva;
					anterior[arc->v] = actual;
				}
				});
		}
		delete[] visitado;
	}

	//Vertices del camino de menor peso entre origen y destino; vacia si no hay camino
	Lista<int> caminoMinimo(int origen, int destino) {
		Lista<int> camino;
		if (destino < 0 || destino >= cantidad) return camino;
		T* distancia = new T[cantidad];
		int* anterior = new int[cantidad];
		dijkstra(origen, distancia, anterior);

		if (distancia[destino] != -1) {
			Pila<int> pila;
			for (int v = destino; v != -1; v = anterior[v]) pila.apilar(v);
			while (!pila.esVacia()) camino.agregaFinal(pila.desapilar());
		}
		delete[] distancia;
		delete[] anterior;
		return camino;
	}
};
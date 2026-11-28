#pragma once
#include <vector>
using namespace std;

template<class T, T vacio = -1>
class CGrafo {
private:
	class CArco {
	public:
		T info;
		int v; //índice del vértice de llegada
		CArco(int vLlegada) {
			info = vacio;
			v = vLlegada;
		}
	};

	class CVertice {
	public:
		T info;
		vector<CArco*>* ady; //Lista de Adyacencia

		CVertice() {
			info = vacio;
			ady = new vector<CArco*>();
		}
	};
	//Lista de vértices
	vector<CVertice*>* vertices;

public:
	CGrafo() {
		vertices = new vector<CVertice*>();
	}

	//Operaciones del Grafo
	int AgregarVertice(T info) {
		CVertice* vert = new CVertice();
		vert->info = info;
		vertices->push_back(vert);
		return vertices->size() - 1;
	}

	int CantidadVertices() {
		return vertices->size();
	}

	T ObtenerVertice(int v) {
		return (vertices->at(v))->info;
	}

	void ModificarVertice(int v, T info) {
		(vertices->at(v))->info = info;
	}

	//Operaciones del Arco
	int AgregarArco(int v, int vLlegada) {
		CVertice* vert = vertices->at(v);
		//Crear el objeto Arco
		CArco* arc = new CArco(vLlegada);
		vert->ady->push_back(arc);
		return vert->ady->size() - 1;
	}

	int CantidadArcos(int v) {
		return (vertices->at(v))->ady->size();
	}

	T ObtenerArco(int v, int apos) {
		CVertice* vert = vertices->at(v);
		return (vert->ady->at(apos))->info;
	}

	void ModificarArco(int v, int apos, T info) {
		CVertice* vert = vertices->at(v);
		(vert->ady->at(apos))->info = info;
	}

	int ObtenerVerticeLlegada(int v, int apos) {
		CVertice* vert = vertices->at(v);
		return (vert->ady->at(apos))->v; //índice del vértice de llegada
	}
};
// ==========================================
// SGA-DO: Sistema de Gestión Académica
// Alineado al Diagrama UML y al informe de Entregable #1
// Implementación en C++ - Entregable #6
// ==========================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
#include <iomanip>
#include <stdexcept>
#include <cctype>
#include <windows.h>

using namespace std;

// ==========================================
// JERARQUÍA DE PROGRAMA ACADÉMICO
// ==========================================

class ProgramaAcademico {
protected:
    string nombrePrograma;

public:
    explicit ProgramaAcademico(const string& nombre) : nombrePrograma(nombre) {}
    virtual ~ProgramaAcademico() = default;

    string getNombrePrograma() const {
        return nombrePrograma;
    }

    float calcularPromedio(const vector<float>& notas) const {
        if (notas.empty()) {
            return 0.0f;
        }
        float suma = 0.0f;
        for (float n : notas) {
            suma += n;
        }
        return suma / static_cast<float>(notas.size());
    }

    virtual bool calcularAprobacion(const vector<float>& notas) const = 0;
    virtual ProgramaAcademico* clonar() const = 0;
};

class Curso : public ProgramaAcademico {
public:
    Curso() : ProgramaAcademico("Curso") {}

    bool calcularAprobacion(const vector<float>& notas) const override {
        if (notas.size() < 3) {
            return false;
        }
        // Regla UML: Promedio >= 10/20
        return calcularPromedio(notas) >= 10.0f;
    }

    ProgramaAcademico* clonar() const override {
        return new Curso(*this);
    }
};

class Diplomado : public ProgramaAcademico {
public:
    Diplomado() : ProgramaAcademico("Diplomado") {}

    bool calcularAprobacion(const vector<float>& notas) const override {
        if (notas.size() < 3) {
            return false;
        }
        // Regla UML: Promedio >= 14/20
        return calcularPromedio(notas) >= 14.0f;
    }

    ProgramaAcademico* clonar() const override {
        return new Diplomado(*this);
    }
};

class Bootcamp : public ProgramaAcademico {
public:
    Bootcamp() : ProgramaAcademico("Bootcamp") {}

    bool calcularAprobacion(const vector<float>& notas) const override {
        if (notas.size() < 3) {
            return false;
        }
        // Regla UML: Ninguna nota < 14/20
        for (float nota : notas) {
            if (nota < 14.0f) {
                return false;
            }
        }
        return true;
    }

    ProgramaAcademico* clonar() const override {
        return new Bootcamp(*this);
    }
};

// ==========================================
// JERARQUÍA DE PERSONAS
// ==========================================

class Persona {
private:
    string cedula;
    string nombreCompleto;
    string correoElectronico;

public:
    Persona(const string& ced, const string& nombre, const string& correo)
        : cedula(ced), nombreCompleto(nombre), correoElectronico(correo) {}

    virtual ~Persona() = default;

    string getCedula() const { return cedula; }
    string getNombreCompleto() const { return nombreCompleto; }
    string getCorreoElectronico() const { return correoElectronico; }
};

class Alumno : public Persona {
private:
    ProgramaAcademico* programa; // Propiedad dinámica gestionada con new/delete
    vector<float> notas;          // Máximo 3 notas

public:
    Alumno(const string& ced, const string& nombre, const string& correo, ProgramaAcademico* prog)
        : Persona(ced, nombre, correo), programa(prog) {}

    ~Alumno() override {
        delete programa;
        programa = nullptr;
    }

    bool agregarNota(float nota) {
        if (notas.size() < 3) {
            notas.push_back(nota);
            return true;
        }
        return false;
    }

    bool eliminarNotaEnPosicion(size_t pos) {
        if (pos < notas.size()) {
            notas.erase(notas.begin() + static_cast<long>(pos));
            return true;
        }
        return false;
    }

    const vector<float>& getNotas() const {
        return notas;
    }

    ProgramaAcademico* getPrograma() const {
        return programa;
    }
};

class Profesor : public Persona {
private:
    string especialidadAcademica;
    string materiaAsignada;

public:
    Profesor(const string& ced, const string& nombre, const string& correo,
             const string& especialidad, const string& materia)
        : Persona(ced, nombre, correo),
          especialidadAcademica(especialidad),
          materiaAsignada(materia) {}

    string getEspecialidadAcademica() const { return especialidadAcademica; }
    string getMateriaAsignada() const { return materiaAsignada; }
};

// ==========================================
// ESTRUCTURA PARA PILA DE DESHACER (LIFO)
// ==========================================

struct AccionNota {
    string cedulaAlumno;
    size_t posicion;
    float valorNota;
};

// ==========================================
// UTILIDADES DE ENTRADA Y TEXTO
// ==========================================

static string trim(const string& str) {
    size_t inicio = 0;
    while (inicio < str.size() && isspace(static_cast<unsigned char>(str[inicio]))) {
        ++inicio;
    }
    size_t fin = str.size();
    while (fin > inicio && isspace(static_cast<unsigned char>(str[fin - 1]))) {
        --fin;
    }
    return str.substr(inicio, fin - inicio);
}

static string normalizarPrograma(const string& entrada) {
    string limpio = trim(entrada);
    if (limpio.empty()) return "";
    for (size_t i = 0; i < limpio.size(); ++i) {
        char c = static_cast<char>(tolower(static_cast<unsigned char>(limpio[i])));
        limpio[i] = (i == 0) ? static_cast<char>(toupper(static_cast<unsigned char>(c))) : c;
    }
    return limpio;
}

static int leerEnteroValidado(const string& mensaje) {
    while (true) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            throw runtime_error("Error de lectura en entrada estándar.");
        }
        string limpia = trim(linea);
        if (limpia.empty()) {
            cout << "Error: Ingrese un valor numérico válido\n";
            continue;
        }
        try {
            size_t idx = 0;
            int valor = stoi(limpia, &idx);
            if (idx != limpia.size()) {
                cout << "Error: Ingrese un valor numérico válido\n";
                continue;
            }
            return valor;
        } catch (...) {
            cout << "Error: Ingrese un valor numérico válido\n";
        }
    }
}

static float leerFloatValidado(const string& mensaje) {
    while (true) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            throw runtime_error("Error de lectura en entrada estándar.");
        }
        string limpia = trim(linea);
        if (limpia.empty()) {
            cout << "Error: Ingrese un valor numérico válido\n";
            continue;
        }
        try {
            size_t idx = 0;
            float valor = stof(limpia, &idx);
            if (idx != limpia.size()) {
                cout << "Error: Ingrese un valor numérico válido\n";
                continue;
            }
            return valor;
        } catch (...) {
            cout << "Error: Ingrese un valor numérico válido\n";
        }
    }
}

// ==========================================
// CLASE PRINCIPAL DE CONTROL SGA-DO
// ==========================================

class SGADO {
private:
    vector<Alumno*> listaAlumnos;
    vector<Profesor*> listaProfesores;
    stack<AccionNota> pilaDeshacer;
    queue<Alumno*> colaCertificados;

    ProgramaAcademico* crearProgramaPorNombre(const string& tipo) const {
        string norm = normalizarPrograma(tipo);
        if (norm == "Curso") return new Curso();
        if (norm == "Diplomado") return new Diplomado();
        if (norm == "Bootcamp") return new Bootcamp();
        return nullptr;
    }

    Alumno* buscarAlumnoPorCedula(const string& cedula) {
        for (Alumno* al : listaAlumnos) {
            if (al != nullptr && al->getCedula() == cedula) {
                return al;
            }
        }
        return nullptr;
    }

    bool existeProfesorPorCedula(const string& cedula) const {
        for (const Profesor* pr : listaProfesores) {
            if (pr != nullptr && pr->getCedula() == cedula) {
                return true;
            }
        }
        return false;
    }

    void limpiarColaCertificados() {
        while (!colaCertificados.empty()) {
            colaCertificados.pop();
        }
    }

public:
    SGADO() {
        cargarDeArchivosTxt();
    }

    ~SGADO() {
        liberarMemoria();
    }

    void liberarMemoria() {
        limpiarColaCertificados();

        for (Alumno* al : listaAlumnos) {
            delete al;
        }
        listaAlumnos.clear();

        for (Profesor* pr : listaProfesores) {
            delete pr;
        }
        listaProfesores.clear();

        while (!pilaDeshacer.empty()) {
            pilaDeshacer.pop();
        }
    }

    void registrarAlumno() {
        cout << "\n--- Registro de Alumno ---\n";
        string cedula, nombre, correo, tipoProg;

        cout << "Ingrese cédula: ";
        getline(cin, cedula);
        cedula = trim(cedula);

        if (cedula.empty()) {
            cout << "Error: La cédula no puede estar vacía.\n";
            return;
        }

        if (buscarAlumnoPorCedula(cedula) != nullptr) {
            cout << "Error: Ya existe un alumno con esta cédula.\n";
            return;
        }

        cout << "Ingrese nombre completo: ";
        getline(cin, nombre);
        nombre = trim(nombre);

        cout << "Ingrese correo electrónico: ";
        getline(cin, correo);
        correo = trim(correo);

        ProgramaAcademico* progObj = nullptr;
        while (progObj == nullptr) {
            cout << "Ingrese programa (Curso/Diplomado/Bootcamp): ";
            getline(cin, tipoProg);
            progObj = crearProgramaPorNombre(tipoProg);
            if (progObj == nullptr) {
                cout << "Error: Programa inválido. Opciones: Curso, Diplomado o Bootcamp.\n";
            }
        }

        Alumno* nuevoAlumno = new Alumno(cedula, nombre, correo, progObj);
        listaAlumnos.push_back(nuevoAlumno);
        guardarEnArchivosTxt();
        cout << "Alumno registrado exitosamente.\n";
    }

    void registrarProfesor() {
        cout << "\n--- Registro de Profesor ---\n";
        string cedula, nombre, correo, especialidad, materia;

        cout << "Ingrese cédula: ";
        getline(cin, cedula);
        cedula = trim(cedula);

        if (cedula.empty()) {
            cout << "Error: La cédula no puede estar vacía.\n";
            return;
        }

        if (existeProfesorPorCedula(cedula)) {
            cout << "Error: Ya existe un profesor con esta cédula.\n";
            return;
        }

        cout << "Ingrese nombre completo: ";
        getline(cin, nombre);
        nombre = trim(nombre);

        cout << "Ingrese correo electrónico: ";
        getline(cin, correo);
        correo = trim(correo);

        cout << "Ingrese especialidad académica: ";
        getline(cin, especialidad);
        especialidad = trim(especialidad);

        cout << "Ingrese materia asignada: ";
        getline(cin, materia);
        materia = trim(materia);

        Profesor* nuevoProfesor = new Profesor(cedula, nombre, correo, especialidad, materia);
        listaProfesores.push_back(nuevoProfesor);
        guardarEnArchivosTxt();
        cout << "Profesor registrado exitosamente.\n";
    }

    void ingresarNota() {
        cout << "\n--- Registrar Notas a un Alumno ---\n";
        string cedula;
        cout << "Ingrese la cédula del alumno: ";
        getline(cin, cedula);
        cedula = trim(cedula);

        Alumno* alumno = buscarAlumnoPorCedula(cedula);
        if (alumno == nullptr) {
            cout << "Error: Alumno no encontrado.\n";
            return;
        }

        const vector<float>& notasActuales = alumno->getNotas();
        if (notasActuales.size() >= 3) {
            cout << "Error: El alumno ya tiene las 3 notas registradas.\n";
            return;
        }

        cout << "\nAlumno: " << alumno->getNombreCompleto()
             << " | Programa: " << alumno->getPrograma()->getNombrePrograma() << "\n";
        cout << "Notas registradas actualmente: [";
        for (size_t i = 0; i < notasActuales.size(); ++i) {
            cout << notasActuales[i] << (i + 1 < notasActuales.size() ? ", " : "");
        }
        cout << "]\n";

        while (true) {
            float nota = leerFloatValidado("Ingrese la nueva nota (0 a 20): ");
            if (nota >= 0.0f && nota <= 20.0f) {
                size_t pos = alumno->getNotas().size();
                alumno->agregarNota(nota);
                pilaDeshacer.push(AccionNota{cedula, pos, nota});
                guardarEnArchivosTxt();
                cout << "Nota registrada correctamente.\n";
                break;
            }
            cout << "Error: La nota debe estar entre 0 y 20.\n";
        }
    }

    void deshacerUltimaNota() {
        cout << "\n--- Deshacer Último Registro de Nota ---\n";
        if (pilaDeshacer.empty()) {
            cout << "No hay notas registradas en la pila para deshacer.\n";
            return;
        }

        AccionNota ultimaAccion = pilaDeshacer.top();
        pilaDeshacer.pop();

        Alumno* alumno = buscarAlumnoPorCedula(ultimaAccion.cedulaAlumno);
        if (alumno != nullptr && alumno->eliminarNotaEnPosicion(ultimaAccion.posicion)) {
            guardarEnArchivosTxt();
            cout << "Último registro deshecho: Se eliminó la nota "
                 << ultimaAccion.valorNota << " del alumno con cédula "
                 << ultimaAccion.cedulaAlumno << ".\n";
        } else {
            cout << "No se pudo revertir la nota en el registro actual.\n";
        }
    }

    void procesarCertificados() {
        cout << "\n--- Generar Cola de Certificados ---\n";
        limpiarColaCertificados();

        for (Alumno* alumno : listaAlumnos) {
            if (alumno != nullptr && alumno->getPrograma() != nullptr) {
                const vector<float>& notas = alumno->getNotas();
                if (notas.size() == 3 && alumno->getPrograma()->calcularAprobacion(notas)) {
                    colaCertificados.push(alumno);
                }
            }
        }

        string separador(41, '=');
        ofstream archivo("certificados_pendientes.txt", ios::out | ios::trunc);
        if (!archivo.is_open()) {
            cout << "Error: No se pudo crear o abrir certificados_pendientes.txt.\n";
            return;
        }

        archivo << separador << "\n";
        archivo << "REPORTE DE CERTIFICADOS PENDIENTES\n";
        archivo << separador << "\n";
        archivo << "Total de graduandos en cola: " << colaCertificados.size() << "\n";

        size_t idx = 1;
        while (!colaCertificados.empty()) {
            Alumno* al = colaCertificados.front();
            colaCertificados.pop();

            string progNombre = al->getPrograma()->getNombrePrograma();
            float promedio = al->getPrograma()->calcularPromedio(al->getNotas());
            string estatus = (progNombre == "Bootcamp")
                                 ? "APROBADO (Cumple regla de ninguna nota < 14)"
                                 : "APROBADO";

            archivo << idx++ << ". [" << al->getCedula() << "] " << al->getNombreCompleto() << "\n";
            archivo << "- Programa: " << progNombre << "\n";
            archivo << "- Promedio Final: " << fixed << setprecision(1) << promedio << "\n";
            archivo << "- Estatus: " << estatus << "\n";
        }

        archivo << separador << "\n";
        archivo << "* Fin del reporte - Generado por SGA-DO *\n";
        archivo.close();

        cout << "Cola de certificados generada correctamente.\n";
        cout << "Total de alumnos aprobados en cola: " << (idx - 1) << "\n";
    }

    void mostrarReporteGeneral() const {
        cout << "\n================ REPORTE GENERAL ================\n";
        cout << "\n--- ALUMNOS REGISTRADOS ---\n";
        if (listaAlumnos.empty()) {
            cout << "No hay alumnos registrados.\n";
        } else {
            for (const Alumno* al : listaAlumnos) {
                const vector<float>& notas = al->getNotas();
                cout << "\nCédula: " << al->getCedula()
                     << " | Nombre: " << al->getNombreCompleto() << "\n";
                cout << "Correo: " << al->getCorreoElectronico()
                     << " | Programa: " << al->getPrograma()->getNombrePrograma() << "\n";
                cout << "Notas: [";
                for (size_t i = 0; i < notas.size(); ++i) {
                    cout << notas[i] << (i + 1 < notas.size() ? ", " : "");
                }
                cout << "]\n";

                if (notas.size() < 3) {
                    cout << "Estado: Pendiente de notas\n";
                } else {
                    float promedio = al->getPrograma()->calcularPromedio(notas);
                    cout << "Promedio: " << fixed << setprecision(2) << promedio << "\n";
                    if (al->getPrograma()->calcularAprobacion(notas)) {
                        cout << "Estado: Aprobado\n";
                    } else {
                        cout << "Estado: Reprobado\n";
                    }
                }
            }
        }

        cout << "\n--- PROFESORES REGISTRADOS ---\n";
        if (listaProfesores.empty()) {
            cout << "No hay profesores registrados.\n";
        } else {
            for (const Profesor* pr : listaProfesores) {
                cout << "\nCédula: " << pr->getCedula()
                     << " | Nombre: " << pr->getNombreCompleto() << "\n";
                cout << "Correo: " << pr->getCorreoElectronico()
                     << " | Especialidad: " << pr->getEspecialidadAcademica()
                     << " | Materia: " << pr->getMateriaAsignada() << "\n";
            }
        }

        cout << "\n=================================================\n";
    }

    void guardarEnArchivosTxt() const {
        ofstream fAlumnos("alumnos.txt", ios::out | ios::trunc);
        if (fAlumnos.is_open()) {
            for (const Alumno* al : listaAlumnos) {
                const vector<float>& notas = al->getNotas();
                fAlumnos << al->getCedula() << ","
                         << al->getNombreCompleto() << ","
                         << al->getCorreoElectronico() << ","
                         << al->getPrograma()->getNombrePrograma();

                for (float n : notas) {
                    fAlumnos << "," << n;
                }
                fAlumnos << "\n";
            }
            fAlumnos.close();
        }

        ofstream fProfesores("profesores.txt", ios::out | ios::trunc);
        if (fProfesores.is_open()) {
            for (const Profesor* pr : listaProfesores) {
                fProfesores << pr->getCedula() << ","
                            << pr->getNombreCompleto() << ","
                            << pr->getCorreoElectronico() << ","
                            << pr->getEspecialidadAcademica() << ","
                            << pr->getMateriaAsignada() << "\n";
            }
            fProfesores.close();
        }
    }

    void cargarDeArchivosTxt() {
        liberarMemoria();

        ifstream fAlumnos("alumnos.txt", ios::in);
        if (fAlumnos.is_open()) {
            string linea;
            while (getline(fAlumnos, linea)) {
                linea = trim(linea);
                if (linea.empty()) continue;

                vector<string> campos;
                stringstream ss(linea);
                string token;
                while (getline(ss, token, ',')) {
                    campos.push_back(trim(token));
                }

                if (campos.size() >= 4) {
                    string cedula = campos[0];
                    string nombre = campos[1];
                    string correo = campos[2];
                    string progNombre = campos[3];

                    ProgramaAcademico* progObj = crearProgramaPorNombre(progNombre);
                    if (progObj == nullptr) {
                        progObj = new Curso();
                    }

                    Alumno* alumno = new Alumno(cedula, nombre, correo, progObj);
                    for (size_t i = 4; i < campos.size(); ++i) {
                        if (!campos[i].empty()) {
                            try {
                                float nota = stof(campos[i]);
                                alumno->agregarNota(nota);
                            } catch (...) {
                                // Ignora valores malformados al leer
                            }
                        }
                    }
                    listaAlumnos.push_back(alumno);
                }
            }
            fAlumnos.close();
        }

        ifstream fProfesores("profesores.txt", ios::in);
        if (fProfesores.is_open()) {
            string linea;
            while (getline(fProfesores, linea)) {
                linea = trim(linea);
                if (linea.empty()) continue;

                vector<string> campos;
                stringstream ss(linea);
                string token;
                while (getline(ss, token, ',')) {
                    campos.push_back(trim(token));
                }

                if (campos.size() >= 5) {
                    Profesor* prof = new Profesor(campos[0], campos[1], campos[2], campos[3], campos[4]);
                    listaProfesores.push_back(prof);
                }
            }
            fProfesores.close();
        }
    }
};

// ==================================================
// FUNCIÓN PRINCIPAL DEL SISTEMA SGA-DO
// ==================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    SGADO sga;

    while (true) {
        cout << "\n==================================================\n";
        cout << "SGA-DO: SISTEMA DIPLOMADOS ONLINE\n";
        cout << "==================================================\n";
        cout << "1. Registrar Alumno\n";
        cout << "2. Registrar Profesor\n";
        cout << "3. Registrar Notas a un Alumno\n";
        cout << "4. Deshacer Último Registro de Nota\n";
        cout << "5. Generar Cola de Certificados\n";
        cout << "6. Mostrar Reporte General\n";
        cout << "7. Salir\n";
        cout << "==================================================\n";

        try {
            int opcion = leerEnteroValidado("Seleccione una opción (1-7): ");

            switch (opcion) {
                case 1:
                    sga.registrarAlumno();
                    break;
                case 2:
                    sga.registrarProfesor();
                    break;
                case 3:
                    sga.ingresarNota();
                    break;
                case 4:
                    sga.deshacerUltimaNota();
                    break;
                case 5:
                    sga.procesarCertificados();
                    break;
                case 6:
                    sga.mostrarReporteGeneral();
                    break;
                case 7:
                    sga.guardarEnArchivosTxt();
                    sga.liberarMemoria();
                    cout << "\nCerrando SGA Diplomados Online. ¡Hasta luego!\n";
                    return 0;
                default:
                    cout << "Opción inválida. Por favor, seleccione un número del 1 al 7.\n";
                    break;
            }
        } catch (const exception& ex) {
            cout << "Error: " << ex.what() << "\n";
            break;
        }
    }

    return 0;
}
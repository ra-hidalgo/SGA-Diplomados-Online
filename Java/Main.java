import java.io.*;
import java.util.*;
// ==========================================
// SGA-DO: Sistema de Gestión Académica
// Alineado al Diagrama UML y al informe de Entregable #1
// Rafael Hidalgo | Entregable #5 Implementación en Java
// ==========================================

// ==========================================
// 1. JERARQUÍA DE PROGRAMAS ACADÉMICOS
// ==========================================
abstract class ProgramaAcademico {
    protected String nombrePrograma;

    public ProgramaAcademico(String nombrePrograma) {
        this.nombrePrograma = nombrePrograma;
    }

    public String getNombrePrograma() {
        return nombrePrograma;
    }

    public float calcularPromedio(List<Float> notas) {
        if (notas == null || notas.isEmpty()) {
            return 0.0f;
        }
        float suma = 0;
        for (float nota : notas) {
            suma += nota;
        }
        return suma / notas.size();
    }

    // Método polimórfico para evaluar la aprobación según el tipo de programa
    public abstract boolean evaluarAprobacion(List<Float> notas);
}

class Curso extends ProgramaAcademico {
    public Curso() {
        super("Curso");
    }

    @Override
    public boolean evaluarAprobacion(List<Float> notas) {
        if (notas.size() < 3) return false;
        return calcularPromedio(notas) >= 10.0f;
    }
}

class Diplomado extends ProgramaAcademico {
    public Diplomado() {
        super("Diplomado");
    }

    @Override
    public boolean evaluarAprobacion(List<Float> notas) {
        if (notas.size() < 3) return false;
        return calcularPromedio(notas) >= 14.0f;
    }
}

class Bootcamp extends ProgramaAcademico {
    public Bootcamp() {
        super("Bootcamp");
    }

    @Override
    public boolean evaluarAprobacion(List<Float> notas) {
        if (notas.size() < 3) return false;
        for (float nota : notas) {
            if (nota < 14.0f) {
                return false; // Reprobado si tiene al menos una nota menor a 14
            }
        }
        return true;
    }
}

// ==========================================
// 2. JERARQUÍA DE PERSONAS
// ==========================================
abstract class Persona {
    private String cedula;
    private String nombreCompleto;
    private String correoElectronico;

    public Persona(String cedula, String nombreCompleto, String correoElectronico) {
        this.cedula = cedula;
        this.nombreCompleto = nombreCompleto;
        this.correoElectronico = correoElectronico;
    }

    public String getCedula() {
        return cedula;
    }

    public String getNombreCompleto() {
        return nombreCompleto;
    }

    public String getCorreoElectronico() {
        return correoElectronico;
    }
}

class Alumno extends Persona {
    private List<Float> notas;
    private ProgramaAcademico programa;

    public Alumno(String cedula, String nombreCompleto, String correoElectronico, ProgramaAcademico programa) {
        super(cedula, nombreCompleto, correoElectronico);
        this.programa = programa;
        this.notas = new ArrayList<>();
    }

    public List<Float> getNotas() {
        return notas;
    }

    public ProgramaAcademico getPrograma() {
        return programa;
    }

    public boolean agregarNota(float nota) {
        if (notas.size() < 3) {
            notas.add(nota);
            return true;
        }
        return false;
    }

    public void removerUltimaNota() {
        if (!notas.isEmpty()) {
            notas.remove(notas.size() - 1);
        }
    }

    public float obtenerPromedio() {
        return programa.calcularPromedio(notas);
    }

    public boolean estaAprobado() {
        return programa.evaluarAprobacion(notas);
    }

    public String toTxtFormat() {
        float n1 = notas.size() > 0 ? notas.get(0) : 0;
        float n2 = notas.size() > 1 ? notas.get(1) : 0;
        float n3 = notas.size() > 2 ? notas.get(2) : 0;

        String s1 = (n1 % 1 == 0) ? String.valueOf((int) n1) : String.valueOf(n1);
        String s2 = (n2 % 1 == 0) ? String.valueOf((int) n2) : String.valueOf(n2);
        String s3 = (n3 % 1 == 0) ? String.valueOf((int) n3) : String.valueOf(n3);

        return getCedula() + ", " + getNombreCompleto() + ", " + getCorreoElectronico() + ", "
                + programa.getNombrePrograma() + ", " + s1 + ", " + s2 + ", " + s3;
    }
}

class Profesor extends Persona {
    private String especialidadAcademica;
    private String materiaAsignada;

    public Profesor(String cedula, String nombreCompleto, String correoElectronico,
                    String especialidadAcademica, String materiaAsignada) {
        super(cedula, nombreCompleto, correoElectronico);
        this.especialidadAcademica = especialidadAcademica;
        this.materiaAsignada = materiaAsignada;
    }

    public String getEspecialidadAcademica() {
        return especialidadAcademica;
    }

    public String getMateriaAsignada() {
        return materiaAsignada;
    }

    public String toTxtFormat() {
        return getCedula() + ", " + getNombreCompleto() + ", " + getCorreoElectronico() + ", "
                + especialidadAcademica + ", " + materiaAsignada;
    }
}

// ==========================================
// 3. CLASE AUXILIAR PARA LA PILA (LIFO)
// ==========================================
class RegistroNotaAccion {
    private Alumno alumno;
    private float notaAgregada;

    public RegistroNotaAccion(Alumno alumno, float notaAgregada) {
        this.alumno = alumno;
        this.notaAgregada = notaAgregada;
    }

    public Alumno getAlumno() {
        return alumno;
    }

    public float getNotaAgregada() {
        return notaAgregada;
    }
}

// ==========================================
// 4. CLASE PRINCIPAL Y CONTROLADOR SGADO (MAIN)
// ==========================================
public class Main {
    private static final String ARCHIVO_ALUMNOS = "alumnos.txt";
    private static final String ARCHIVO_PROFESORES = "profesores.txt";
    private static final String ARCHIVO_CERTIFICADOS = "certificados_pendientes.txt";

    private static List<Alumno> listaAlumnos = new ArrayList<>();
    private static List<Profesor> listaProfesores = new ArrayList<>();
    private static Stack<RegistroNotaAccion> pilaHistorialNotas = new Stack<>();
    private static Scanner scanner = new Scanner(System.in);

    public static void main(String[] args) {
        cargarProfesoresDesdeArchivo();
        cargarAlumnosDesdeArchivo();

        int opcion = 0;
        while (opcion != 7) {
            mostrarMenu();
            try {
                String entrada = scanner.nextLine().trim();
                if (entrada.isEmpty()) {
                    throw new NumberFormatException();
                }
                opcion = Integer.parseInt(entrada);

                switch (opcion) {
                    case 1:
                        registrarAlumno();
                        break;
                    case 2:
                        registrarProfesor();
                        break;
                    case 3:
                        registrarNotaAlumno();
                        break;
                    case 4:
                        deshacerUltimaNota();
                        break;
                    case 5:
                        generarColaCertificados();
                        break;
                    case 6:
                        mostrarReporteGeneral();
                        break;
                    case 7:
                        guardarTodosLosAlumnos();
                        guardarTodosLosProfesores();
                        listaAlumnos.clear();
                        listaProfesores.clear();
                        pilaHistorialNotas.clear();
                        System.out.println("\nCerrando SGA Diplomados Online. ¡Hasta luego!");
                        break;
                    default:
                        System.out.println("\nError: Seleccione una opción válida entre 1 y 7.");
                }
            } catch (NumberFormatException e) {
                System.out.println("\nError: Ingrese un valor numérico válido.");
            }
        }
        scanner.close();
    }

    private static void mostrarMenu() {
        System.out.println("\n==================================================");
        System.out.println("         SGA-DO: SISTEMA DIPLOMADOS ONLINE         ");
        System.out.println("==================================================");
        System.out.println("1. Registrar Alumno");
        System.out.println("2. Registrar Profesor");
        System.out.println("3. Registrar Notas a un Alumno");
        System.out.println("4. Deshacer Último Registro de Nota");
        System.out.println("5. Generar Cola de Certificados");
        System.out.println("6. Mostrar Reporte General");
        System.out.println("7. Salir");
        System.out.println("==================================================");
        System.out.print("Seleccione una opción (1-7): ");
    }

    private static void registrarAlumno() {
        System.out.println("\n--- REGISTRAR NUEVO ALUMNO ---");
        System.out.print("Ingrese cédula: ");
        String cedula = scanner.nextLine().trim();

        if (buscarAlumnoPorCedula(cedula) != null) {
            System.out.println("Error: Ya existe un alumno registrado con la cédula " + cedula);
            return;
        }

        System.out.print("Nombre Completo: ");
        String nombre = scanner.nextLine().trim();

        System.out.print("Correo Electrónico: ");
        String correo = scanner.nextLine().trim();

        ProgramaAcademico programa = null;
        while (programa == null) {
            System.out.print("Tipo de Programa (Curso / Diplomado / Bootcamp): ");
            String tipo = scanner.nextLine().trim();
            programa = instanciarPrograma(tipo);
            if (programa == null) {
                System.out.println("Error: Programa no válido. Escriba Curso, Diplomado o Bootcamp.");
            }
        }

        Alumno nuevoAlumno = new Alumno(cedula, nombre, correo, programa);
        listaAlumnos.add(nuevoAlumno);
        guardarTodosLosAlumnos();
        System.out.println("Alumno registrado y guardado en " + ARCHIVO_ALUMNOS + " con éxito.");
    }

    private static void registrarProfesor() {
        System.out.println("\n--- REGISTRAR NUEVO PROFESOR ---");
        System.out.print("Ingrese cédula: ");
        String cedula = scanner.nextLine().trim();

        for (Profesor p : listaProfesores) {
            if (p.getCedula().equalsIgnoreCase(cedula)) {
                System.out.println("Error: Ya existe un profesor registrado con la cédula " + cedula);
                return;
            }
        }

        System.out.print("Nombre Completo: ");
        String nombre = scanner.nextLine().trim();

        System.out.print("Correo Electrónico: ");
        String correo = scanner.nextLine().trim();

        System.out.print("Especialidad Académica (ej. Python, Java, C++): ");
        String especialidad = scanner.nextLine().trim();

        System.out.print("Materia Asignada: ");
        String materia = scanner.nextLine().trim();

        Profesor nuevoProfesor = new Profesor(cedula, nombre, correo, especialidad, materia);
        listaProfesores.add(nuevoProfesor);
        guardarTodosLosProfesores();
        System.out.println("Profesor registrado y guardado en " + ARCHIVO_PROFESORES + " con éxito.");
    }

    private static void registrarNotaAlumno() {
        System.out.println("\n--- REGISTRAR NOTAS A UN ALUMNO ---");
        System.out.print("Ingrese la Cédula del alumno: ");
        String cedula = scanner.nextLine().trim();

        Alumno alumno = buscarAlumnoPorCedula(cedula);
        if (alumno == null) {
            System.out.println("No se encontró ningún alumno con la cédula: " + cedula);
            return;
        }

        if (alumno.getNotas().size() >= 3) {
            System.out.println("El alumno " + alumno.getNombreCompleto() + " ya tiene el máximo de 3 notas registradas: " + alumno.getNotas());
            return;
        }

        System.out.println("Alumno: " + alumno.getNombreCompleto() + " | Programa: " + alumno.getPrograma().getNombrePrograma());
        System.out.println("Notas actuales: " + alumno.getNotas());

        try {
            System.out.print("Ingrese la nueva calificación (0 - 20): ");
            float nota = Float.parseFloat(scanner.nextLine().trim());

            if (nota < 0 || nota > 20) {
                System.out.println("Advertencia: La nota está fuera del rango estándar (0-20), pero se registrará para pruebas.");
            }

            if (alumno.agregarNota(nota)) {
                pilaHistorialNotas.push(new RegistroNotaAccion(alumno, nota));
                guardarTodosLosAlumnos();
                System.out.println("Nota " + nota + " agregada correctamente y guardada en disco.");
            }
        } catch (NumberFormatException e) {
            System.out.println("Error: Ingrese un valor numérico válido.");
        }
    }

    private static void deshacerUltimaNota() {
        System.out.println("\n--- DESHACER ÚLTIMO REGISTRO DE NOTA (CTRL+Z) ---");
        if (pilaHistorialNotas.isEmpty()) {
            System.out.println("No hay registros recientes de notas en la pila para deshacer.");
            return;
        }

        RegistroNotaAccion ultimaAccion = pilaHistorialNotas.pop();
        Alumno alumno = ultimaAccion.getAlumno();
        alumno.removerUltimaNota();
        guardarTodosLosAlumnos();

        System.out.println("Acción deshecha: Se eliminó la nota (" + ultimaAccion.getNotaAgregada()
                + ") del alumno " + alumno.getNombreCompleto() + " [" + alumno.getCedula() + "].");
    }

    private static void generarColaCertificados() {
        System.out.println("\n--- GENERANDO COLA DE CERTIFICADOS ---");
        cargarAlumnosDesdeArchivo();

        Queue<Alumno> colaGraduandos = new LinkedList<>();

        for (Alumno alumno : listaAlumnos) {
            if (alumno.estaAprobado()) {
                colaGraduandos.offer(alumno);
            }
        }

        int totalGraduandos = colaGraduandos.size();

        try (PrintWriter writer = new PrintWriter(new FileWriter(ARCHIVO_CERTIFICADOS))) {
            writer.println("=========================================");
            writer.println("REPORTE DE CERTIFICADOS PENDIENTES");
            writer.println("=========================================");
            writer.println("Total de graduandos en cola: " + totalGraduandos);

            int contador = 1;
            while (!colaGraduandos.isEmpty()) {
                Alumno graduando = colaGraduandos.poll();
                String prog = graduando.getPrograma().getNombrePrograma();
                String estatusTexto = prog.equalsIgnoreCase("Bootcamp")
                        ? "APROBADO (Cumple regla de ninguna nota < 14)"
                        : "APROBADO";

                writer.println(contador + ". [" + graduando.getCedula() + "] " + graduando.getNombreCompleto());
                writer.println("- Programa: " + prog);
                writer.printf(Locale.US, "- Promedio Final: %.1f%n", graduando.obtenerPromedio());
                writer.println("- Estatus: " + estatusTexto);
                contador++;
            }

            writer.println("=========================================");
            writer.println("* Fin del reporte - Generado por SGA-DO *");

            System.out.println("Proceso completado. Se exportaron " + totalGraduandos + " graduandos a '" + ARCHIVO_CERTIFICADOS + "'.");
        } catch (IOException e) {
            System.out.println("Error al escribir el archivo de certificados: " + e.getMessage());
        }
    }

    private static void mostrarReporteGeneral() {
        cargarProfesoresDesdeArchivo();
        cargarAlumnosDesdeArchivo();

        System.out.println("\n==================================================");
        System.out.println("          REPORTE GENERAL - SGA-DO                ");
        System.out.println("==================================================");

        System.out.println("\n--- PROFESORES ACTIVOS (" + listaProfesores.size() + ") ---");
        if (listaProfesores.isEmpty()) {
            System.out.println("No hay profesores registrados.");
        } else {
            for (Profesor p : listaProfesores) {
                System.out.printf("[%s] %s | Correo: %s | Esp: %s | Materia: %s%n",
                        p.getCedula(), p.getNombreCompleto(), p.getCorreoElectronico(),
                        p.getEspecialidadAcademica(), p.getMateriaAsignada());
            }
        }

        System.out.println("\n--- ALUMNOS REGISTRADOS (" + listaAlumnos.size() + ") ---");
        if (listaAlumnos.isEmpty()) {
            System.out.println("No hay alumnos registrados.");
        } else {
            for (Alumno a : listaAlumnos) {
                String estatus = a.estaAprobado() ? "APROBADO" : "REPROBADO";
                System.out.printf(Locale.US, "[%s] %s | Programa: %s | Notas: %s | Promedio: %.1f | Estatus: %s%n",
                        a.getCedula(), a.getNombreCompleto(), a.getPrograma().getNombrePrograma(),
                        a.getNotas(), a.obtenerPromedio(), estatus);
            }
        }
        System.out.println("==================================================");
    }

    // --- MÉTODOS DE PERSISTENCIA Y UTILIDADES ---

    private static Alumno buscarAlumnoPorCedula(String cedula) {
        for (Alumno a : listaAlumnos) {
            if (a.getCedula().equalsIgnoreCase(cedula)) {
                return a;
            }
        }
        return null;
    }

    private static ProgramaAcademico instanciarPrograma(String tipo) {
        if (tipo.equalsIgnoreCase("Curso")) {
            return new Curso();
        } else if (tipo.equalsIgnoreCase("Diplomado")) {
            return new Diplomado();
        } else if (tipo.equalsIgnoreCase("Bootcamp")) {
            return new Bootcamp();
        }
        return null;
    }

    private static void guardarTodosLosAlumnos() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(ARCHIVO_ALUMNOS))) {
            for (Alumno a : listaAlumnos) {
                writer.println(a.toTxtFormat());
            }
        } catch (IOException e) {
            System.out.println("Error al guardar alumnos en disco: " + e.getMessage());
        }
    }

    private static void guardarTodosLosProfesores() {
        try (PrintWriter writer = new PrintWriter(new FileWriter(ARCHIVO_PROFESORES))) {
            for (Profesor p : listaProfesores) {
                writer.println(p.toTxtFormat());
            }
        } catch (IOException e) {
            System.out.println("Error al guardar profesores: " + e.getMessage());
        }
    }

    private static void cargarAlumnosDesdeArchivo() {
        File archivo = new File(ARCHIVO_ALUMNOS);
        if (!archivo.exists()) return;

        listaAlumnos.clear();
        try (BufferedReader reader = new BufferedReader(new FileReader(archivo))) {
            String linea;
            while ((linea = reader.readLine()) != null) {
                if (linea.trim().isEmpty()) continue;
                String[] partes = linea.split(",");
                if (partes.length >= 7) {
                    String cedula = partes[0].trim();
                    String nombre = partes[1].trim();
                    String correo = partes[2].trim();
                    String tipoProg = partes[3].trim();

                    ProgramaAcademico prog = instanciarPrograma(tipoProg);
                    if (prog != null) {
                        Alumno alumno = new Alumno(cedula, nombre, correo, prog);
                        for (int i = 4; i <= 6; i++) {
                            float nota = Float.parseFloat(partes[i].trim());
                            if (nota > 0) {
                                alumno.agregarNota(nota);
                            }
                        }
                        listaAlumnos.add(alumno);
                    }
                }
            }
        } catch (IOException | NumberFormatException e) {
            System.out.println("Error al leer " + ARCHIVO_ALUMNOS + ": " + e.getMessage());
        }
    }

    private static void cargarProfesoresDesdeArchivo() {
        File archivo = new File(ARCHIVO_PROFESORES);
        if (!archivo.exists()) return;

        listaProfesores.clear();
        try (BufferedReader reader = new BufferedReader(new FileReader(archivo))) {
            String linea;
            while ((linea = reader.readLine()) != null) {
                if (linea.trim().isEmpty()) continue;
                String[] partes = linea.split(",");
                if (partes.length >= 5) {
                    Profesor prof = new Profesor(
                            partes[0].trim(),
                            partes[1].trim(),
                            partes[2].trim(),
                            partes[3].trim(),
                            partes[4].trim()
                    );
                    listaProfesores.add(prof);
                }
            }
        } catch (IOException e) {
            System.out.println("Error al leer " + ARCHIVO_PROFESORES + ": " + e.getMessage());
        }
    }
}
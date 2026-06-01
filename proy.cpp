#include <iostream>
#include <vector>
#include <ctime>
#include <sstream> 
#include <iomanip>
using namespace std;

//para poder hacer un formato del timpo en una de forma de hora, minutos, segundos

string formatoTiempo(double segundos) {
    int h = (int)segundos / 3600;
    int m = ((int)segundos % 3600) / 60;
    int s = (int)segundos % 60;
    ostringstream r;
    if (h > 0) r << h << "h ";
    if (m > 0) r << m << "m ";
    r << s << "s";
    return r.str();
}


//iniciamos a hacer las clases, definiendo la informacion que tiene que llevar cada trabajador
class empleado {
protected:
    int m_id;
    string m_nombre;
    string m_departamento;
    int m_entrada;

public:
    empleado(int id, string nombre, string departamento, int entrada) {
        m_id = id;
        m_nombre = nombre;
        m_departamento = departamento;
        m_entrada = entrada; 
    }

    //getters
    string getnombre() {
        return m_nombre;
    }
    int getid() {
        return m_id;
    }
    int getentrada() {
        return m_entrada;
    }
    string getdepartamento() {
        return m_departamento;
    }


    //utilizamos este void para poder mostrar que es la informacion que te da el software al querer consultar.
    void mostrarInfo() {
        cout << "=== FICHA DE HOY ===" << endl;
        cout << "ID: " << m_id << endl;
        cout << "Nombre: " << m_nombre << endl;
        cout << "Departamento: " << m_departamento << endl;
        cout << "Hora de entrada hoy: " << m_entrada << endl;
    }
    void salida() {
        cout << "No puedes salir aún, se ocupa más información." << endl;
    }
    void mostrarsueldo() {
        cout << "No puedo decirte tu sueldo sin tu posición." << endl;
    }
};

//Subclase para el departamento al que van
class area : public empleado {
protected:
    int m_opciones;
    string m_posicion;
    double m_sueldo; //Es el sueldo por hora

public:
    double horasalida = 0.0;
    double sustitutosueldo = 0.0;

    area(int id, string nombre, string departamento, int entrada, int opciones) : empleado(id, nombre, departamento, entrada) {
        m_sueldo = calcularsueldo(opciones);
    }

    //utilizamos switches para dar presupuesto segun el departamento
    double calcularsueldo(int op) {
        switch (op) {
        case 1:
            m_posicion = "Gerente de planta";
            return 150.0;
        case 2:
            m_posicion = "Ingeniero";
            return 110.0;
        case 3:
            m_posicion = "Supervisor de producción";
            return 90.0;
        case 4:
            m_posicion = "Operador";
            return 65.0;
        default:
            m_posicion = "Puesto desconocido";
            return 0.0;
        }
    }
    string getposicion() {
        return m_posicion;
    }

 

    //informacion adicional de consulta
    void mostrarInfo() {
        empleado::mostrarInfo();
        cout << "Posición dentro del área de " << m_departamento << ":" << m_posicion << endl;
        cout << "Sueldo: " << m_sueldo << "$" << endl;
    }

    //para poder tneer los segundos que estuvo trabajando y con el formatoTiempo, sacar cuanto es en horas, minutos, segundos
    void salida(double segundos) {
        double horas = segundos / 3600.0;
        sustitutosueldo = m_sueldo * horas;
        cout << "=====Adios=====" << endl;
        cout << "Tiempo trabajado: " << formatoTiempo(segundos) << endl;
        cout << "Hoy gano: $" << fixed << setprecision(2) << sustitutosueldo << endl;
    }


    void mostrarsueldo(double segundos) {  //Falta agregar lo del sueldo de cuanto se ha generado que será con el sustituto del sueldo y una regla de tres para calcularlo 
        double horas = segundos / 3600.0;
        sustitutosueldo = m_sueldo * horas;
        cout << "Tiempo dentro del estacionamiento: " << formatoTiempo(segundos) << endl;
        cout << "Por el tiempo que trabajo ha ganado: " << fixed << setprecision(2) << sustitutosueldo << endl;
      
    }
};
 
//crear vector de los lugares de estacionamientopara tenerlo como en un mapa
class Estacionamiento
{
private:
    vector<bool> lugares;

public:
    Estacionamiento()
    {
        lugares.resize(50, false);

    }
    int asignarLugar() {
        for (int i = 0; i < 50; i++)
        {
            if (lugares[i] == false)
            {
                lugares[i] = true;
                return i + 1;
            }
        }
        return-1;

    }

        void lugarVacio(int num) {
        lugares[num - 1] = false;
    }
};

//con esta seccion se realizo una manera de conseguir el id del empleado y de ahi mandarlo al vector
area* buscarEmpleado(vector<area>& empleados, int id) {
    for (auto& e : empleados)
        if (e.getid() == id) return &e;
    return nullptr;
}

struct Registro {
    int    id;
    int    lugar;
    time_t tiempoEntrada;  
};

int main()
{
    //base de datos de empleados
    vector<area> empleados = {
        {1001, "Jo", "Ingeniero", 7, 2 },
        { 1002, "Da", "Ingenierio", 12, 2 },
        { 1003, "Ed", "Contador", 5, 2 },
        { 1004, "Ru", "Ingeniero", 12, 2 },
        { 1005, "O", "Contador", 12, 2 },
        { 2001, "Di", "Contador", 5, 2 },
        { 2002, "Ga", "Ingenierior", 12, 2 },
        { 2003, "Lu", "Contador", 7, 2 },
        { 2004, "Ma", "Contador", 7, 2  },
        { 2005, "Da", "Ingeniero", 7, 2 },

    };


    Estacionamiento parking;
    vector<Registro> registros;
    int opcion;

    //parte visual del codigo, donde te da un menu al ingresar el cual te deja realizar 3 distintas funciones
    cout << "==============================\n"
        << " Bienvenido a CETYS engineering\n"
        << "==============================\n";

    while (true) {
        cout << "\n Menu empleados\n";
        cout << "1. Entrada - Clock in\n"
            << "2. Salir - Clock out\n"
            << "3. Consulta - ganancias\n";



        cout << "\n Ingresar opcion: ";
        cin >> opcion;

        //en el caso de que el usuaario presione 1 le va pedir id, y de ahi buscarlo en la base de dato de id
        switch (opcion) {
        case 1: {
            int id;
            cout << "Ingresar tu ID: ";
            cin >> id;
            area* emp = buscarEmpleado(empleados, id);
            if (!emp) {
                cout << "El empleado no existe.\n"; break;
            }

            //aqui con auto se dirige al vector y ademas se comprueba si ya esta el trabajador
            bool clockIn = false;
            for (auto& r : registros)
                if (r.id == id)
                {
                    clockIn = true; break;
                }
            if (clockIn) {
                cout << "Ya estas en el estacionamiento.\n"; break;
            }

            int lugar = parking.asignarLugar();
            if (lugar == -1) { cout << "Sin espacios disponibles.\n"; break; }

            //Para guardar cuando ingreso con el tiempo que ha corrio del cron
            Registro ingreso;
            ingreso.id = id;
            ingreso.lugar = lugar;
            ingreso.tiempoEntrada = time(nullptr);
            registros.push_back(ingreso); //Esto basicamente manda el usuario ingresado hasta el final del estacionamiento


            cout << "\nPluma se abre\n";
            cout << "Bienvenido, " << emp->getnombre() << "!\n";
            cout << "Tu espacio es el #" << lugar << "\n";
            cout << "Pluma se cierra\n";
            break;
        }

        case 2: {
            int id, hora;
            cout << "Ingresar matricula: ";
            cin >> id;
            area* emp = buscarEmpleado(empleados, id);
            if (!emp) {
                cout << "Matricula no encontrao.\n"; break;
            }

            int lugarAsignado = -1; //calculo y variables utilizadas para liberar un lugar
            int idx = -1;
            time_t entrada;
            for (int i = 0; i < (int)registros.size(); i++) {
                if (registros[i].id == id) {
                    lugarAsignado = registros[i].lugar;
                    entrada = registros[i].tiempoEntrada;
                    idx = i;
                    break;
                }
            }
            if (lugarAsignado == -1) {
                cout << "No tienes una entrada rgistrada.\n"; break;
            }

            //usar difftime para sacar la diferencia entre hora entrada y salida
            double segundos = difftime(time(nullptr), entrada);

            parking.lugarVacio(lugarAsignado);
            registros.erase(registros.begin() + idx); //abree los registros y lo que hace es libra el lugar en el vector

            cout << "\nPluma se abre\n";
            emp->salida(segundos);
            cout << "Espacio #" << lugarAsignado << " liberado.\n";
            cout << "Pluma se cierra\n";
            break;
        }

        case 3: {
            int id;
            cout << "Ingresa tu matricula: ";
            cin >> id;

            area* emp = buscarEmpleado(empleados, id);
            if (!emp) {
                cout << "Empleado no encontrado.\n"; break;
            }

            int lugarAsignado = -1;
            time_t entrada;
            for (auto& r : registros) {
                if (r.id == id) {
                    lugarAsignado = r.lugar;
                    entrada = r.tiempoEntrada;
                    break;
                }
            }
            if (lugarAsignado == -1) { cout << "No haz sido registrado.\n"; break; }

            // Calcular segundos transcurridos con el crono
            double segundos = difftime(time(nullptr), entrada);

            emp->mostrarInfo();             //aqui se usan los voids establecidos anteriormente
            cout << "Espacio asignado: #" << lugarAsignado << endl;
            emp->mostrarsueldo(segundos);   
            break;
        }



        }


    }

};
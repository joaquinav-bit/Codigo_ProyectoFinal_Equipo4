#include <iostream>
using namespace std;

class empleado{
    protected:
    int m_id;
    string m_nombre;
    string m_departamento;
    int m_entrada;


    public:
    //constructor
    empleado(int id, string nombre, string departamento, int entrada){
        m_id = id;
        m_nombre= nombre;
        m_departamento = departamento;
        m_entrada = entrada; //Falta validar la entrada 
    }

    //getters
    string getnombre(){
        return m_nombre;
    }
    int getid(){
        return m_id;
    }
     int getentrada(){
        return m_entrada;
    }
    string getdepartamento(){
        return m_departamento;
    }

    void mostrarInfo(){
        cout << "=== FICHA DE HOY ===" << endl;
        cout << "ID: " << m_id << endl;
        cout << "Nombre: " << m_nombre << endl;
        cout << "Departamento: " << m_departamento << endl;
        cout << "Hora de entrada hoy: " << m_entrada << endl;
    }
    void salida(){
        cout << "No puedes salir aún, se ocupa más información." << endl;
    }
    void mostrarsueldo(){
        cout << "No puedo decirte tu sueldo sin tu posición." << endl;
    }
};

//Subclase para el departamento al que van
class area: public empleado{
    protected:
    int m_opciones;
    string m_posicion;
    double m_sueldo; //Es el sueldo por hora
    
    public:
    area(int id, string nombre, string departamento, int entrada, int opciones): empleado(id, nombre, departamento, entrada){
        m_sueldo = calcularsueldo(opciones);
    }
    double calcularsueldo(int op){
        switch(op){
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
    string getposicion(){
        return m_posicion;
    }
    void mostrarInfo(){
        mostrarInfo();
        cout << "Posición dentro del área de " << m_departamento << ":" << m_posicion << endl;
        cout << "Sueldo: " << m_sueldo << "$" << endl;
    }
    void salida(){
        cout << " === SALIDA ===" << endl;
        cout << area:: m_nombre  << " ha salido y generó " << //Sueldo << "$ hoy." << endl;
    }
};
class Estacionamiento
{
    private:
    vector<bool> lugares;

    public:
        Estacionamiento()
        {
            lugares.resize(50,false);

        }
        for(int i = 0; i < 100; i++)
        {
            if(lugares[i] == false)
            {
                lugares[i] = true;
                return i + 1;
            }
        }
        return-1
}

void lugarVacio(int lugares)
{
    lugar[lugares-1]=false;
}

};

int main()
{
    vector<empleado> empleados=
    {
        {"1001", "Jo", "Ingeniero", "7" }
        {"1002", "Da", "Ingenierio", "12"}
        {"1003", "Ed", "Contador", "5"}
        {"1004", "Ru", "Ingeniero", "12" }
        {"1005", "O", "Contador", "12"}
        {"2001", "Di", "Contador", "5"}
        {"2002", "Ga", "Ingenierior", "12"}
        {"2003", "Lu", "Contador", "7"}
        {"2004", "Ma", "Contador", "7"}
        {"2005", "Da", "Ingeniero", "7"}

    }



}

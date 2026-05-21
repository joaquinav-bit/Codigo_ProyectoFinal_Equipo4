#include <iostream>
#include <vector>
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
        m_entrada = entrada;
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
};

//Subclase para el departamento al que van
class area: public empleado{
    protected:
    string m_posicion;
    
    public:
    area(int id, string nombre, string departamento, int entrada, string posicion): empleado(id, nombre, departamento, entrada){
        m_posicion = posicion;
    }
    string getposicion(){
        return m_posicion;
    }
    void mostrarInfo(){
        mostrarInfo();
        cout << "Posición dentro del área de " << m_departamento << ":" << m_posicion << endl;
    }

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
        {"1006", "Di", "Contador", "5"}
        {"1007", "Ga", "Ingenierior", "12"}
        {"1008", "Lu", "Contador", "7"}
        {"1009", "Ma", "Contador", "7"}
        {"1010", "Da", "Ingeniero", "7"}

    }



}

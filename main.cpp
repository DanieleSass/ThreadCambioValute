#include <iostream>
#include <mutex>
#include <thread>

#include  <fstream>


using namespace std;
typedef struct{
    long long time;
    float euro_dollaro;
    float euro_sterlina;
    float sterlina_dollaro;
} Dato ;


float EuroSterlina(void);
float SterlinaDollaro(void);
float EuroDollaro(void);
void ScriviNelFile();

#define cambioEuroDollari = 34,5;
#define cambioEuroSterlina = 34,5;
#define cambioSterlinaDollaro = 34,5;

mutex m;
bool continua;
ofstream file("file.csv");
Dato dati;
int main(){
    continua=true;

    thread t1(EuroSterlina);
    thread t2(SterlinaDollaro);
    thread t3(EuroDollaro);

    this_thread::sleep_for(chrono::milliseconds(5));
    continua=false;

    t1.join();
    t2.join();
    t3.join();
    cout<<"Fine";
    file.close();

return 0;
}

float EuroSterlina() {
    while (continua) {
        m.lock();
            dati.euro_sterlina=1;
        m.unlock();
    }

}
float SterlinaDollaro() {
    while (continua) {
        m.lock();
        dati.sterlina_dollaro=1;
        m.unlock();
    }
}
float EuroDollaro() {
    while (continua) {
        m.lock();
        dati.euro_dollaro=1;
        m.unlock();
    }
}

void ScriviNelFile() {
    string ris;
    ris = to_string(dati.time)+";"+to_string(dati.euro_dollaro)+";"+to_string(dati.euro_sterlina)+";"+to_string(dati.sterlina_dollaro);
    file<<ris;
}
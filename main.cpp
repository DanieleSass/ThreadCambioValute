#include <iostream>
#include <mutex>
#include <thread>
#include <ctime>    //per timestamp

#include  <fstream>


using namespace std;
typedef struct{
    time_t time;
    float euro_dollaro;
    float euro_sterlina;
    float sterlina_dollaro;
} Dato ;


float EuroSterlina(void);
float SterlinaDollaro(void);
float EuroDollaro(void);
void ScriviNelFile();

#define cambioEuroDollari 1.16f;
#define cambioEuroSterlina 0.87f;
#define cambioSterlinaDollaro 1.34f;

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
    srand(time(NULL) );
    while (continua) {
        m.lock();
            dati.euro_sterlina= cambioEuroSterlina + rand()%10 - rand()%10;
            dati.time = time(nullptr);
        m.unlock();
    }

}
float SterlinaDollaro() {
    srand(time(NULL) *2);   //diverso dagli altri
    while (continua) {
        m.lock();
        dati.sterlina_dollaro= cambioSterlinaDollaro + rand()%10 - rand()%10;
        dati.time = time(nullptr);
        m.unlock();
    }
}
float EuroDollaro() {
    srand(time(NULL) *3);   //seed diverso dagli altri
    while (continua) {
        m.lock();
        dati.euro_dollaro= cambioEuroDollari + rand()%10 - rand()%10;
        dati.time = time(nullptr);
        m.unlock();
    }
}

void ScriviNelFile() {
    string ris;
    ris = to_string(dati.time)+";"+to_string(dati.euro_dollaro)+";"+to_string(dati.euro_sterlina)+";"+to_string(dati.sterlina_dollaro )+ '\n';
    file<<ris;
}
#include <iostream>
#include <mutex>
#include <thread>
#include <ctime>    //per timestamp

#include <string>
#include  <fstream>


using namespace std;
typedef struct{
    time_t time;
    float euro_dollaro;
    float euro_sterlina;
    float sterlina_dollaro;
} Dato ;


void EuroSterlina(void);
void SterlinaDollaro(void);
void EuroDollaro(void);
void ScriviNelFile();

float CalcolaPrezzo(float);

#define cambioEuroDollari 1.16f
#define cambioEuroSterlina 0.87f
#define cambioSterlinaDollaro 1.34f

mutex m;
bool continua;
ofstream file("file.csv");
Dato dati;

int main(){
    continua=true;
    file<<"Tempo;Euro-Dollaro;Euro-Sterlina;Sterlina-Dollaro\n";

    thread t1(EuroSterlina);
    thread t2(SterlinaDollaro);
    thread t3(EuroDollaro);

    thread t4 (ScriviNelFile);

    this_thread::sleep_for(chrono::seconds(5));
    continua=false;

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    cout<<"Fine";
    file.close();

return 0;
}

void EuroSterlina() {
    srand(time(NULL) );
    while (continua) {
    this_thread::sleep_for(chrono::milliseconds(100));
        m.lock();
            dati.euro_sterlina= CalcolaPrezzo(cambioEuroSterlina);
            dati.time = time(nullptr);
        m.unlock();
    }

}
void SterlinaDollaro() {
    srand(time(NULL) *2);   //diverso dagli altri
    while (continua) {
        this_thread::sleep_for(chrono::milliseconds(100));
        m.lock();
        dati.sterlina_dollaro= CalcolaPrezzo(cambioSterlinaDollaro);
        dati.time = time(nullptr);
        m.unlock();
    }
}
void EuroDollaro() {
    srand(time(NULL) *3);   //seed diverso dagli altri
    while (continua) {
        this_thread::sleep_for(chrono::milliseconds(100));
        m.lock();
        dati.euro_dollaro= CalcolaPrezzo(cambioEuroDollari);
        dati.time = time(nullptr);
        m.unlock();
    }
}

void ScriviNelFile() {
    string ris;
    while(continua){
    this_thread::sleep_for(chrono::seconds(1));
        m.lock();
        ris = to_string(dati.time)+";"+to_string(dati.euro_dollaro)+";"+to_string(dati.euro_sterlina)+";"+to_string(dati.sterlina_dollaro )+ '\n';
        m.unlock();
        cout<<ris;
        file<<ris;

    }
}

float CalcolaPrezzo(float f) {
    float percentuale= ((float) (+rand()%10 - rand()%10));
    float prezzo =f + percentuale*f /100;
    return prezzo;
}

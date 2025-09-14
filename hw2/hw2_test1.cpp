#include <vector>
#include <iostream>
using namespace std;

static constexpr double POS = 12.0;   // рівень для логічного 0 (start, data=0)
static constexpr double NEG = -12.0;  // рівень для логічної 1 (idle/stop, data=1)

static double logicToVolt(int bit){
    // логічний 0 -> +12В; логічна 1 -> -12В
    if(bit == 0){
        return POS;
    }else{
        return NEG;
    }
}

static int voltToLogic(double v){
    // у RS-232: негативна напруга => логічна 1; позитивна/нульова => логічний 0
    if(v < 0.0){
        return 1;
    }else{
        return 0;
    }
}

//функція бере букву наприклад "A" і перетворює її на 9 сигналів
int rs232c_encode(double *volts, int volts_size, const char *msg, int size){
//double *volts → масив (скринька), куди ми будемо складати значення напруг.
//const char *msg → повідомлення (текст), яке передаємо.
// size  = кількість символів
    int idx = 0; //це як вказівник пальцем: у яку клітинку масиву volts ми зараз записуємо.

    // Перевірка місця: потрібно 9 * size елементів
    if(volts_size < 9 * size){
        return -1; // не вистачає місця у вихідному масиві
    }

    //Якщо msg = "A[", то цикл спочатку обробить "A", потім "[".
    //c & 0x7F → це «обнуляє» 8-й біт, бо RS-232 у завданні працює з 7-бітними символами.
    for(int i = 0; i < size; i++){
        unsigned char c = (unsigned char)msg[i];
        unsigned char sevenBits = c & 0x7F;

        // 1) START bit (логічний 0 -> +12В)
        volts[idx] = logicToVolt(0);
        idx++;

        // 2) 7 DATA bits (LSB -> MSB)
        for (int b = 0; b < 7; b++) {
            int bit = (sevenBits >> b) & 1; // b-й біт
            volts[idx] = logicToVolt(bit);  // 0 -> +12, 1 -> -12
            idx++;
        }

        // 3) STOP bit (логічна 1 -> -12В)
        volts[idx] = logicToVolt(1);
        idx++;
    }
    //idx — це просто лічильник: скільки значень ми записали.
    //Наприклад, якщо ми кодували "A" → 9 значень, якщо "AB" → 18.
    return idx;
}

int main(){
    const char* text = "A";     // спробуй і з "[" потім
    int n = 1;                  // скільки символів кодуємо
    double volts[9];            // рівно 9 позицій (на 1 символ)

    int used = rs232c_encode(volts, 9, text, n);
    cout << "used = " << used << "\n";
    for (int i = 0; i < used; i++) {
        cout << (volts[i] >= 0 ? "+" : "") << volts[i]
             << ( (i+1)%9==0 ? " | " : " " );
    }
    cout << "\n";
    return 0;
}

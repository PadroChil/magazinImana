#include <iostream>
#include <windows.h>
#include <string>

using namespace std;


const double XXX = 999; 

void inputProduct(int startIdx, int count, const string& categoryName, string names[], double prices[],
    double& totalSum, double sumCategory[], int qtyCategory[]) 
{
    for (int i = 0; i < count; i++) 
    {
        cout << "Выберите " << categoryName << " " << names[startIdx + i] << " (|введите 1, чтобы выбрать | введите 2, чтобы пропустить|): ";
        int num;
        cin >> num; 
        if (num != 1) continue; 
        cout << "Введите количество литров: ";
        double qty;
        cin >> qty;

        double cost = prices[startIdx + i] * qty;
        totalSum += cost;

        
        sumCategory[i] += cost;
        qtyCategory[i] += qty;
    }
}

int main() 
{
    SetConsoleOutputCP(1251);

    string names[] = 
    { "Яблочный", "Апельсиновый", "Абрикосовый", "Грушевый",
                      "Томатный", "Луковый", "Огуречный",
                      "Чесночный", "Петрушевый" };
    double prices[] = { 50, 55, 60, 45, 40, 35, 38, 70, 65 };

    bool chooseFruits = false, chooseVeggies = false, chooseTeas = false;
    char ch;

    cout << "\t Магазин 'Соки Имана' \n";
    cout << "Выберите категорию которую хотите купить\n";
    cout << "Фруктовые соки? (q/w): ";
    cin >> ch;
    if (ch == 'q' || ch == 'Q') chooseFruits = true;

    cout << "Овощные соки? (q/w): ";
    cin >> ch;
    if (ch == 'q' || ch == 'Q') chooseVeggies = true;

    cout << "Чаи? (q/w): ";
    cin >> ch;
    if (ch == 'q' || ch == 'Q') chooseTeas = true;

    double totalSum = 0; 
    double totalDiscount = 0; 
    double discount13 = 0, discount5 = 0;

    int onionLitrCount = 0;

    double sumFruit[] = { 0,0,0,0 };
    int qtyFruit[] = { 0,0,0,0 };

    double sumVeggies[] = { 0,0,0 };
    int qtyVeggies[] = { 0,0,0 };

    double sumTeas[] = { 0,0 };
    int qtyTeas[] = { 0,0 };

    
    if (chooseFruits) 
    {
        inputProduct(0, 4, "фруктовый сок:", names, prices, totalSum, sumFruit, qtyFruit);
    }
   
    if (chooseVeggies) 
    {
        inputProduct(4, 3, "овощный сок:", names, prices, totalSum, sumVeggies, qtyVeggies);
    }
   
    if (chooseTeas) 
    {
        inputProduct(7, 2, "чай:", names, prices, totalSum, sumTeas, qtyTeas);
    }

    
    if (totalSum > XXX)
    {
        double discountAmt = totalSum * 0.13;
        totalDiscount += discountAmt;
        discount13 = discountAmt;
        cout << "Применена скидка 13% на весь чек: " << discountAmt << " рублей.\n";
    }

    
    int freeLitreCount = 0;
    for (int i = 0; i < sizeof(qtyVeggies) / sizeof(qtyVeggies[0]); i++) 
    {
        if (names[4 + i] == "Луковый") 
        {
            
            int qty = (int)qtyVeggies[i];
            freeLitreCount += (qty / 4); 
        }
    }

    double priceOnion = prices[5]; 
    double valueOfFreeLitre = priceOnion * freeLitreCount;
    totalSum -= valueOfFreeLitre;

    cout << "\n--- Итог ---" << endl;
    cout << "Общая сумма: " << totalSum + valueOfFreeLitre << " рублей" << endl;
    cout << "Общие скидки: " << totalDiscount << " рублей" << endl;
    cout << "К оплате: " << totalSum << " рублей" << endl;
    cout << " (учитываем " << freeLitreCount << " бесплатных литров лукового сока)" << endl;

    return 0;
}
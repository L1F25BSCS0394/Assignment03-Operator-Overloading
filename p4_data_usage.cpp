#include <iostream>
#include <fstream>
using namespace std;
class Data {
private:
    int gb;
    int mb;
    void fix();
public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data& d) const;
    bool operator>(const Data& d) const;
    friend ostream& operator<<(ostream& out, const Data& d);
    friend istream& operator>>(istream& in, Data& d);
};
void Data::fix() {
    gb = gb + mb / 1024;
    mb = mb % 1024;}
Data::Data(int gb, int mb) {
    this->gb = gb;
    this->mb = mb;
    fix();}
Data Data::operator+(const Data& d) const {
    Data result(gb + d.gb, mb + d.mb);
    return result;}
bool Data::operator>(const Data& d) const {
    int first = gb * 1024 + mb;
    int second = d.gb * 1024 + d.mb;
    return first > second;}
ostream& operator<<(ostream& out, const Data& d) {
    out << d.gb << " GB " << d.mb << " MB";
    return out;}
istream& operator>>(istream& in, Data& d) {
    in >> d.gb >> d.mb;
    d.fix();
    return in;}
int main() {
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;
    int days;
    cout << "How many days? ";
    cin >> days;
    if (days <= 0) {
        cout << "Invalid number of days." << endl;
        return 0;}
    Data* usage = new Data[days];
    Data total;
    int highestDay = 0;
    for (int i = 0; i < days; i++) {
        cout << "Day " << i + 1 << " usage (GB MB): ";
        cin >> usage[i];
        total = total + usage[i];
        if (i == 0 || usage[i] > usage[highestDay]) {
            highestDay = i;}}
    ofstream file("usage.txt");
    if (file.is_open()) {
        for (int i = 0; i < days; i++) {
            file << "Day " << i + 1 << ": "
                << usage[i] << endl;}
        file << "Total: " << total << endl;
        file << "Highest: Day " << highestDay + 1 << endl;
        file.close();
        cout << "Report saved to usage.txt" << endl;}
    delete[] usage;
    return 0;
}

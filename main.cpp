#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int* readCSV(const string& filename, int& size) {
    ifstream file(filename);
    if (!file.is_open()) return nullptr;

    char ch;
    size = 1;
    while (file.get(ch)) if (ch == ',') size++;

    int* data = new(nothrow) int[size];
    if (data == nullptr) return nullptr;

    file.clear();
    file.seekg(0);

    for (int i = 0; i < size; i++) {
        file >> data[i];
        file.get();
    }

    return data;
}

void bubbleSort(int* arr, int size) {
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (int i = 0; i < size - 1; i++) {
            if (arr[i] > arr[i+1]) {
                int t = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = t;
                swapped = true;
            }
        }
    }
}

double getMedian(int* arr, int size) {
    if (size % 2 == 1) return arr[size / 2];
    return (arr[(size/2) - 1] + arr[size/2]) / 2.0;
}

double getMean(int* arr, int size) {
    long long sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i];
    return (double)sum / size;
}

int getMode(int* arr, int size) {
    int modeValue = arr[0];
    int bestCount = 1;
    int currentCount = 1;

    for (int i = 1; i < size; i++) {
        if (arr[i] == arr[i-1]) currentCount++;
        else {
            if (currentCount > bestCount) {
                bestCount = currentCount;
                modeValue = arr[i-1];
            }
            currentCount = 1;
        }
    }

    if (currentCount > bestCount) modeValue = arr[size-1];
    return modeValue;
}

int main() {
    cout << "Enter the filename: ";
    string filename;
    cin >> filename;

    int size = 0;
    int* data = readCSV(filename, size);
    if (data == nullptr) return 1;

    bubbleSort(data, size);

    double median = getMedian(data, size);
    double mean = getMean(data, size);
    int mode = getMode(data, size);

    cout << "\nMedian: " << median << endl;
    cout << "Mean: " << mean << endl;
    cout << "Mode: " << mode << endl;

    delete[] data;
    return 0;
}

#include <iostream>
#include <algorithm>
#include <vector>
#include <stdexcept>
#include <sstream>
using namespace std;

class DynamicArray {
protected:
    int* data;
    int size;

public:
    DynamicArray(int arrSize) {
        if (arrSize < 0) {
            throw invalid_argument("Array size cannot be negative");
        }
        size = arrSize;
        data = new int[size]();
    }

    DynamicArray(const DynamicArray& other) : size(other.size), data(new int[other.size]) {
        copy(other.data, other.data + other.size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            copy(other.data, other.data + other.size, data);
        }
        return *this;
    }

    virtual ~DynamicArray() {
        delete[] data;
    }

    void setValue(int index, int value) {
        if (index >= 0 && index < size) {
            if (value >= -100 && value <= 100) {
                data[index] = value;
            } else {
                ostringstream oss;
                oss << "Value " << value << " out of range [-100, 100]";
                throw out_of_range(oss.str());
            }
        } else {
            ostringstream oss;
            oss << "Index " << index << " out of bounds";
            throw out_of_range(oss.str());
        }
    }

    int getValue(int index) const {
        if (index >= 0 && index < size) {
            return data[index];
        } else {
            ostringstream oss;
            oss << "Index " << index << " out of bounds";
            throw out_of_range(oss.str());
        }
    }

    void print() const {
        cout << "Array [size: " << size << "]: ";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << endl;
    }

    void addValue(int value) {
        if (value >= -100 && value <= 100) {
            int* newData = new int[size + 1];
            copy(data, data + size, newData);
            newData[size] = value;
            delete[] data;
            data = newData;
            size++;
        } else {
            ostringstream oss;
            oss << "Value " << value << " out of range [-100, 100]";
            throw out_of_range(oss.str());
        }
    }

    DynamicArray add(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 + val2;
        }
        return result;
    }

    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);
        
        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 - val2;
        }
        
        return result;
    }

    int getSize() const {
        return size;
    }
};

class EnhancedArray : public DynamicArray {
public:
    EnhancedArray(int arrSize) : DynamicArray(arrSize) {}
    
    EnhancedArray(const DynamicArray& other) : DynamicArray(other) {}
    
    double calculateAverage() const {
        if (size == 0) {
            throw runtime_error("Cannot calculate average of empty array");
        }
        
        double sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i];
        }
        return sum / size;
    }
    
    double calculateMedian() {
        if (size == 0) {
            throw runtime_error("Cannot calculate median of empty array");
        }
        
        vector<int> sortedData(data, data + size);
        sort(sortedData.begin(), sortedData.end());
        
        if (size % 2 == 0) {
            return (sortedData[size / 2 - 1] + sortedData[size / 2]) / 2.0;
        } else {
            return sortedData[size / 2];
        }
    }
    
    int getMinElement() const {
        if (size == 0) {
            throw runtime_error("Cannot find minimum in empty array");
        }
        
        int minVal = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] < minVal) {
                minVal = data[i];
            }
        }
        return minVal;
    }
    
    int getMaxElement() const {
        if (size == 0) {
            throw runtime_error("Cannot find maximum in empty array");
        }
        
        int maxVal = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] > maxVal) {
                maxVal = data[i];
            }
        }
        return maxVal;
    }
    
    void printStatistics() const {
        cout << "Array Statistics:" << endl;
        print();
        
        if (size > 0) {
            try {
                cout << "Average: " << calculateAverage() << endl;
                cout << "Minimum: " << getMinElement() << endl;
                cout << "Maximum: " << getMaxElement() << endl;
            } catch (const exception& e) {
                cout << "Error calculating statistics: " << e.what() << endl;
            }
        }
    }
};

int main() {
    try {
        EnhancedArray arr1(5);
        arr1.setValue(0, 10);
        arr1.setValue(1, -50);
        arr1.setValue(2, 100);
        arr1.setValue(3, 75);
        arr1.setValue(4, -25);
        
        cout << "Original array:" << endl;
        arr1.printStatistics();
        
        cout << "\nMedian: " << arr1.calculateMedian() << endl;
        
        EnhancedArray arr2(3);
        arr2.setValue(0, 30);
        arr2.setValue(1, -20);
        arr2.setValue(2, 60);
        
        cout << "\nSecond array:" << endl;
        arr2.printStatistics();
        cout << "Median: " << arr2.calculateMedian() << endl;
        
        arr2.addValue(80);
        cout << "\nAfter adding 80:" << endl;
        arr2.printStatistics();
        
        EnhancedArray emptyArr(0);
        cout << "\nEmpty array test:" << endl;
        emptyArr.printStatistics();
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
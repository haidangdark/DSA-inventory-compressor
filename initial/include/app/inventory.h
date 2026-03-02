#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();
    List1D<T> &operator=(const List1D<T> &other); // them 
    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    

    
    void add(int index ,const T &value);
    void removeAt(int index); 
    string toString() const;
    template <typename U> 
    friend ostream &operator<<(ostream &os, const List1D<T> &list);
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();

    
    List2D<T> &operator=(const List2D<T> &other);
    void removeAt(int index);

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;
    template <typename U> 
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix);
};

struct InventoryAttribute
{
    string name;
    double value;
    
    InventoryAttribute() : name(""), value(0.0) {}  
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
     
    bool operator==(const InventoryAttribute& other) const {
        return name == other.name && value == other.value;
    }
      
    friend std::ostream &operator<<(std::ostream &os, const InventoryAttribute &attr) {
        return os << attr.toString();
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};
// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        pList->add(T());
    }
}


template <typename T>
void List1D<T>::add(int index, const T &value)
{
    // TODO
    if (index < 0 || index > size()) {
        throw std::out_of_range("Index is out of range!");
    }
    pList->add(index, value);
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++) {
        pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i=0; i<other.size();i++){
        pList->add(other.get(i));
    }
   
}


template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other)
{
    //TODO
    if (this != &other){
        delete pList;
        pList = new XArrayList<T>();
        for (int i=0;i<other.size();i++){
            pList->add(other.get(i));
        }
    }
    return *this;
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    delete pList;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is out of range!");
    }
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    if (index < 0 || index > size()) {
        throw std::out_of_range("Index is out of range!");
    }
    if (index==size()) add(value);
    else{
        //pList->get(index)=value;
        pList->removeAt(index);
        pList->add(index,value);
    }
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    return pList->toString();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    // TODO
    os << list.toString();
    return os;
}

template <typename T>
void List1D<T> :: removeAt(int index)
{
    //TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is out of range!");
    }
    pList->removeAt(index);
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();

}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < num_rows; i++) {
        IList<T> *rowCopy = new XArrayList<T>();
        for (int j=0; j<array[i].size();j++){
            rowCopy->add(array[i].get(j));
        }
        pMatrix->add(rowCopy);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < other.rows(); i++) {
        List1D<T> row = other.getRow(i);
        IList<T> *rowCopy = new XArrayList<T>();
        for (int j=0;j<row.size();j++){
            rowCopy->add(row.get(j));
        }
        pMatrix->add(rowCopy);
    }
}


template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other)
{
    //TODO
    if (this != &other){
        int size = pMatrix->size();
        for (int i=0; i<size;i++){
            delete pMatrix->get(i);
        }
        delete pMatrix;
        pMatrix = new XArrayList<IList<T>* >();
        for (int i =0; i<other.rows(); i++){
            List1D<T> row = other.getRow(i);
            IList<T>* copyRow = new XArrayList<T>();
            for (int j=0;j<row.size();j++){
                copyRow->add(row.get(j));
            }
            pMatrix->add(copyRow);
        }
    }
    return *this;
}




template <typename T>
List2D<T>::~List2D()
{
    // TODO
    for (int i = 0; i < pMatrix->size(); i++) {
        delete pMatrix->get(i);
    }
    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    if (rowIndex < 0 || rowIndex > rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    IList<T> *rowCopy = new XArrayList<T>();
    for (int i =0; i<row.size();i++){
        rowCopy->add(row.get(i));
    }




    if (rowIndex == rows()) {
        pMatrix->add(rowCopy);
    }
    else {
        delete pMatrix->get(rowIndex);
        pMatrix->removeAt(rowIndex);
        pMatrix->add(rowIndex,rowCopy);
    }
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    IList<T>* row = pMatrix->get(rowIndex);
    if (colIndex < 0 || colIndex >= row->size()) {
        throw std::out_of_range("Index is out of range!");
    }
    return row->get(colIndex);//
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const// hàm trả về list 1 dd
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    IList<T>* row = pMatrix->get(rowIndex); //lấy thông tin của hàng đó ra
    List1D<T> result; // lấy dữ liệu từ rơư r gáng vào 1 mảng 1 d
    for (int i = 0; i<row->size();i++){
        result.add(row->get(i));// dấu -> là lấy 1 hàm từ file khác, dâu . lấy hàm từ file nàynày
    }
    return result;

}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    std::stringstream ss;
    ss << "[";
    for (int i = 0; i < rows(); i++) {
        ss << pMatrix->get(i)->toString();// lấy 1 hàng ra r dùng tostring của file khác để in ra hàng đó
        if (i < rows() - 1) ss << ", ";
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}


template <typename T>
void List2D<T>::removeAt(int index)
{
    //TODO
    if (index < 0 || index >= rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    delete pMatrix->get(index);
    pMatrix->removeAt(index);
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    //this->attributesMatrix = attributesMatrix;
    //this->productNames = productNames;
    //this->quantities = quantities;
    this->attributesMatrix = List2D<InventoryAttribute>(); // sửa
    this->productNames = List1D<string>(); // sửa
    this->quantities = List1D<int>(); // sửa
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is invalid!");
    }
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is invalid!");
    }
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is invalid!");
    }
    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if(index < 0 || index >= size()) {
        throw std::out_of_range("Index is invalid!");
    }
    quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    /*
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is invalid!");
    }
    List2D<InventoryAttribute> newmatrix;
    for (int i = 0; i < attributesMatrix.rows(); i++) {
        if (i != index) newmatrix.setRow(newmatrix.rows(), attributesMatrix.getRow(i));
    }
    attributesMatrix = newmatrix;

    List1D<string> newProdname;
    for (int i=0; i<productNames.size();i++){
        if (i!=index) newProdname.add(productNames.get(i));
    }
    productNames=newProdname;

    List1D<int> newQty;
    for (int i =0; i<quantities.size();i++){
        if (i!=index) newQty.add(quantities.get(i));
    }
    quantities=newQty;
    */
    if (index < 0 || index >= size()) {
    throw std::out_of_range("Index is invalid!");
    }
    attributesMatrix.removeAt(index);
    productNames.removeAt(index);
    quantities.removeAt(index);
}
/*List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;*/
List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    List1D<string> result;
    List1D<double> sortVal;
    List1D<int> sortQty;
    for (int i = 0; i < size(); i++) {
        List1D<InventoryAttribute> attrs = getProductAttributes(i);
        int qty = getProductQuantity(i);
        double attributeVal = 0.0;
        if (qty >= minQuantity) {
            for (int j = 0; j < attrs.size(); j++) {
                if (attrs.get(j).name == attributeName) {
                    attributeVal = attrs.get(j).value;
                    if (attributeVal >= minValue && attributeVal <= maxValue) {
                        result.add(getProductName(i));
                        sortQty.add(qty);
                        sortVal.add(attributeVal);
                    }
                }
            }
        }

    }

    if (ascending){
        for (int i=0; i<result.size()-1;i++){
            for (int j=0;j<result.size()-i-1;j++){
                if (sortVal.get(j)==sortVal.get(j+1)){
                    if (sortQty.get(j)>sortQty.get(j+1)){
                        string s = result.get(j);
                        result.set(j,result.get(j+1));
                        result.set(j+1,s);

                        double s1 =sortVal.get(j);
                        sortVal.set(j,sortVal.get(j+1));
                        sortVal.set(j+1,s1);

                        int s2 =sortQty.get(j);
                        sortQty.set(j,sortQty.get(j+1));
                        sortQty.set(j+1,s2);
                    }
                }
                else if(sortVal.get(j)>sortVal.get(j+1)){
                        string s = result.get(j);
                        result.set(j,result.get(j+1));
                        result.set(j+1,s);

                        double s1 =sortVal.get(j);
                        sortVal.set(j,sortVal.get(j+1));
                        sortVal.set(j+1,s1);

                        int s2 =sortQty.get(j);
                        sortQty.set(j,sortQty.get(j+1));
                        sortQty.set(j+1,s2);
                }
                
            }
        }
    }
    else{
        for (int i=0; i<result.size()-1;i++){
            for (int j=0;j<result.size()-i-1;j++){
                
                
                if (sortVal.get(j)==sortVal.get(j+1)){
                    if (sortQty.get(j)<=sortQty.get(j+1)){
                        string s = result.get(j);
                        result.set(j,result.get(j+1));
                        result.set(j+1,s);

                        double s1 =sortVal.get(j);
                        sortVal.set(j,sortVal.get(j+1));
                        sortVal.set(j+1,s1);

                        int s2 =sortQty.get(j);
                        sortQty.set(j,sortQty.get(j+1));
                        sortQty.set(j+1,s2);
                    }
                }
                
                else if(sortVal.get(j)<sortVal.get(j+1)){
                        string s = result.get(j);
                        result.set(j,result.get(j+1));
                        result.set(j+1,s);

                        double s1 =sortVal.get(j);
                        sortVal.set(j,sortVal.get(j+1));
                        sortVal.set(j+1,s1);

                        int s2 =sortQty.get(j);
                        sortQty.set(j,sortQty.get(j+1));
                        sortQty.set(j+1,s2);
                }
                
            }
        }
    }
    return result;
}

void InventoryManager::removeDuplicates()
{
    // TODO
    for (int i = 0; i < size(); i++) {
        for (int j = i + 1; j < size(); j++) {
            if (productNames.get(i) == productNames.get(j)) {
                if (attributesMatrix.getRow(i).toString() == attributesMatrix.getRow(j).toString()) {
                    quantities.set(i, quantities.get(i) + quantities.get(j));
                    removeProduct(j);
                    j--;
                }
            }
        }
    }
}


InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2)
{
    // TODO
    InventoryManager result;
    for (int i = 0; i < inv1.size(); i++) {
        result.addProduct(inv1.getProductAttributes(i), inv1.productNames.get(i), inv1.quantities.get(i));
    }
    for (int i = 0; i < inv2.size(); i++) {
        result.addProduct(inv2.getProductAttributes(i), inv2.productNames.get(i), inv2.quantities.get(i));
    }
    return result;
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2,
                             double ratio) const
{
    // TODO
    if (ratio<0) ratio=0;
    if (ratio>1) ratio=1;
    section1=InventoryManager();
    section2 = InventoryManager();
    /*int qty = productNames.size();
    double result = qty * ratio;
    double mfhi = result - static_cast<int>(result);
    int qty1;
    if (mfhi<0.28){
        qty1 = static_cast<int>(result);
    }
    else{
        qty1 = static_cast<int>(result)+1 ;
    }*/
    int qty = productNames.size();
    int qty1 = static_cast<int>(qty * ratio+0.99999);
    
   
    //int qty2 = qty - qty1;
    for (int i=0; i<qty1;i++){
        section1.addProduct(getProductAttributes(i), productNames.get(i), quantities.get(i));
    }
    for (int i=qty1; i<qty;i++){
        section2.addProduct(getProductAttributes(i), productNames.get(i), quantities.get(i));
    }

}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return productNames;
}

List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return quantities;
}

string InventoryManager::toString() const
{
    // TODO
    stringstream ss;
    ss << "InventoryManager[\n";
    ss << "  AttributesMatrix: " << attributesMatrix.toString()<<","<<"\n";
    ss << "  ProductNames: " << productNames.toString() << ","<<"\n";
    ss << "  Quantities: " << quantities.toString() << "\n";
    ss << "]";
    return ss.str();
    
}
#endif 
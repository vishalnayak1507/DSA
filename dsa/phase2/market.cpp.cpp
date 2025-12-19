#include "market.h"
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
using namespace std;

market::market(int argc, char** argv)
{
	
}

struct Client {
    string Client_name;
    int bought;
    int sold;
    int net_trans;
    Client(string Client_name, int bought, int sold, int net_trans): Client_name (Client_name), bought(bought), sold(sold), net_trans(net_trans) {}
};

struct stock {
    string name;
    string quantity;
    stock(string name, string quantity): name(name), quantity(quantity){}
};

struct order {
    int timestamp1;
    int timestamp2;
    string client;
    string order_type;
    int expiry;
    int quantity;
    int price;
    string oc;
    int transaction;
    int buy_stock;
    int sell_stock;
    order (int timestamp1, int timestamp2, string client, string order_type, int expiry, int quantity, int price, string oc, int transaction,int buy_stock, int sell_stock): timestamp1(timestamp1), timestamp2(timestamp2), client(client), order_type(order_type), expiry(expiry), quantity(quantity), price(price), oc(oc), transaction(transaction),buy_stock(buy_stock),sell_stock(sell_stock) {}
};

class MinHeap {
private:

    void swap(order &a, order &b) {
        order temp = a;
        a = b;
        b = temp;
    }
    // Helper function to maintain heap property after inserting an element
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (heap[index].price < heap[parentIndex].price) {
                swap(heap[index], heap[parentIndex]);
                index = parentIndex;
            } else if (heap[index].price == heap[parentIndex].price) {
                if (heap[index].timestamp1 < heap[parentIndex].timestamp1) {
                    swap(heap[index], heap[parentIndex]);
                    index = parentIndex;
                }
                else if (heap[index].timestamp1 == heap[parentIndex].timestamp1){
                    if ( (heap[index].client).compare(heap[parentIndex].client) < 0) {
                        swap(heap[index], heap[parentIndex]);
                        index = parentIndex;
                    }
                    else {
                        break;
                    }
                }
                else {
                    break;
                }
            }
            else {
                break;
            }
        }
        return;
    }


    // Helper function to maintain heap property after extracting the minimum element
    void heapifyDown(int index) {
        int size = heap.size();

            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int smallest = index;

            if (leftChild < size && heap[leftChild].price < heap[smallest].price) {
                smallest = leftChild;
            }
            else if (leftChild < size && heap[leftChild].price == heap[smallest].price) {
                if (leftChild < size && heap[leftChild].timestamp1 < heap[smallest].timestamp1) {
                    smallest = leftChild;
                }
                else if (leftChild < size && heap[leftChild].timestamp1 == heap[smallest].timestamp1) {
                    if (leftChild < size && (heap[leftChild].client).compare(heap[smallest].client) < 0 ) {
                        smallest = leftChild;
                    }
                }
            }

            if (rightChild < size && heap[rightChild].price < heap[smallest].price) {
                smallest = rightChild;
            }
            else if (rightChild < size && heap[rightChild].price == heap[smallest].price) {
                if (rightChild < size && heap[rightChild].timestamp1 < heap[smallest].timestamp1) {
                    smallest = rightChild;
                }
                else if (rightChild < size && heap[rightChild].timestamp1 == heap[smallest].timestamp1) {
                    if (rightChild < size && (heap[rightChild].client).compare(heap[smallest].client) < 0 ) {
                        smallest = rightChild;
                    }
                }
            }

            if (smallest != index) {
                swap(heap[index], heap[smallest]);
                index = smallest;
                heapifyDown(index);
            } else {
                return;
            }
        return;
    }


public:
    vector<order> heap;
    // Function to insert an element into the heap
    void insert1(order value) {
        heap.push_back(value);
        heapifyUp(heap.size() - 1);
    }

    // Function to extract the minimum element from the heap
    void extractMin1() {
        if (heap.empty()) {
            // cout << "Heap is empty!" << endl;
            int pk = 0;
            // return 0; // or any other appropriate handling
        }
        else {
            // if (heap.size() != 1) {
            //     order minElement = heap[0];
            //     order t = heap[0];
            //     heap[0] = heap[heap.size()-1];
            //     heap[heap.size()-1] = t;
            //     heap.pop_back();
            //     heapifyDown(0);
            // }
            // else {
                heap.pop_back();
            // }
            // return minElement;
        }
        return;
        
    }

    void deleteany (int k) {
        swap (heap[k], heap[heap.size()-1]);
        heap.pop_back();
        heapifyDown(k);
    }

//     void printHeap1() {
//         for (const auto& element : heap) {
//             cout << element << " ";
//         }
//         cout << endl;
//     }
// };
};

class MaxHeap {
private:
    

    void swap(order &a, order &b) {
        order temp = a;
        a = b;
        b = temp;
    }

    // Helper function to maintain heap property after inserting an element
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (heap[index].price > heap[parentIndex].price) {
                swap(heap[index], heap[parentIndex]);
                index = parentIndex;
            } else if (heap[index].price == heap[parentIndex].price) {
                if (heap[index].timestamp1 < heap[parentIndex].timestamp1) {
                    swap(heap[index], heap[parentIndex]);
                    index = parentIndex;
                }
                else if (heap[index].timestamp1 == heap[parentIndex].timestamp1){
                    if ( (heap[index].client).compare(heap[parentIndex].client) < 0) {
                        swap(heap[index], heap[parentIndex]);
                        index = parentIndex;
                    }
                    else {
                        return;
                    }
                }
                else {
                    return;
                }
            }
            else {
                return;
            }
        }
        return;
    }

    // Helper function to maintain heap property after extracting the maximum element
    void heapifyDown(int index) {
        int size = heap.size();

            int leftChild = 2 * index + 1;
            int rightChild = 2 * index + 2;
            int largest = index;

            if (leftChild < size && heap[leftChild].price > heap[largest].price) {
                largest = leftChild;
            }
            else if (leftChild < size && heap[leftChild].price == heap[largest].price) {
                if (leftChild < size && heap[leftChild].timestamp1 < heap[largest].timestamp1) {
                    largest = leftChild;
                }
                else if (leftChild < size && heap[leftChild].timestamp1 == heap[largest].timestamp1) {
                    if (leftChild < size && (heap[leftChild].client).compare(heap[largest].client) < 0 ) {
                        largest = leftChild;
                    }
                }
            }

            if (rightChild < size && heap[rightChild].price > heap[largest].price) {
                largest = rightChild;
            }
            else if (rightChild < size && heap[rightChild].price == heap[largest].price) {
                if (rightChild < size && heap[rightChild].timestamp1 < heap[largest].timestamp1) {
                    largest = rightChild;
                }
                else if (rightChild < size && heap[rightChild].timestamp1 == heap[largest].timestamp1) {
                    if (rightChild < size && (heap[rightChild].client).compare(heap[largest].client) < 0 ) {
                        largest = rightChild;
                    }
                }
            }

            if (largest != index) {
                swap(heap[index], heap[largest]);
                index = largest;
                heapifyDown(index);
            } else {
                return;
            }
        return;
    }

public:
    vector<order> heap;
    // Function to insert an element into the heap
    void insert(order value) {
        heap.push_back(value);
        heapifyUp(heap.size() - 1);
    }

    // Function to extract the maximum element from the heap
    void extractMax() {
        if (heap.empty()) {
            int pk = 0;
        }
        else {
            // if (heap.size() != 1) {
            //     order maxElement = heap[0];
            //     order t = heap[0];
            //     heap[0] = heap[heap.size()-1];
            //     heap[heap.size()-1] = t;
            //     heap.pop_back();
            //     heapifyDown(0);
            // }
            // else {
                heap.pop_back();
            // }
            // return maxElement;
        }
        return;
    }

    void deleteany (int k) {
        swap (heap[k], heap[heap.size()-1]);
        heap.pop_back();
        heapifyDown(k);
    }

    // Function to print the elements of the heap
    void printHeap() {
        for (const auto& element : heap) {
            cout << element.price << " ";
        }
        cout << endl;
    }
};

struct order_indicator_max{  
    MaxHeap buy;
    string order_name_buy;
    order_indicator_max (MaxHeap buy, string order_name_buy) :  buy(buy), order_name_buy(order_name_buy){}
};

struct order_indicator_min {
    MinHeap sell;
    string order_name_sell;
    order_indicator_min (MinHeap sell, string order_name_sell) :  sell(sell), order_name_sell(order_name_sell) {}
};

int find_linear_combination_sell (string lin_comb, vector <order_indicator_min> sell_heap) {
    int i = 0;
    while (i<sell_heap.size()) {
        if (sell_heap[i].order_name_sell == lin_comb) {
            return i;
        }
        i++;
    }
    return -1;
}

int find_linear_combination_buy (string lin_comb, vector <order_indicator_max> buy_heap) {

    int i = 0;
    while (i<buy_heap.size()) {
        if (buy_heap[i].order_name_buy == lin_comb) {
            return i;
        }
        i++;
    }
    return -1;
}

void swap(stock& a, stock& b) {
    stock temp = a;
    a = b;
    b = temp;
}

int partition(vector<stock>& vec, int low, int high) {
    string pivot = vec[high].name;
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if ( (vec[j].name).compare(pivot) < 0 ) {
            i++;
            swap(vec[i], vec[j]);
        }
    }

    swap(vec[i + 1], vec[high]);
    return i + 1;
}

void quickSort(vector<stock>& vec, int low, int high) {
    if (low < high) {
        int pi = partition(vec, low, high);

        quickSort(vec, low, pi - 1);
        quickSort(vec, pi + 1, high);
    }
}


void market::start()
{

MinHeap x1;
MaxHeap y1;
string g1 = " ";
string h1 = " ";
order_indicator_min min_order (x1, g1);
order_indicator_max max_order (y1, h1);
vector <order_indicator_min> sell_heap;
vector <order_indicator_max> buy_heap;
int length, Qunatity;
vector<string> orderlist;
string current_order;
int Total_trade = 0;
int trade_count = 0;
int Num_trade = 0;
vector<Client> X;

std::ifstream inputFile("output.txt");
std::string line;
std::getline(inputFile, line);
int p = -1;
int l = 0;
while(true){

    std::getline(inputFile, line);
    if(line == "!@"){
        break;
    }
    if (line == "TL") {
        continue;
    }
    istringstream iss(line);
    string token;
    int z = 0;
    
    vector<string> result;
    while (getline(iss, token, ' ') || getline(iss, token, '#') || getline(iss, token, '$')) {
        result.push_back(token);
    }
order a (0, 0, " ", " ", 0, 0, 0, " ", 0, 0, 0);

string x = result[0];
a.timestamp1 = stoi (x);
a.timestamp2 = stoi (result[0]) + stoi (result[result.size()-1]);
a.client = result[1];
a.order_type = result[2];
z = z + 1;

vector <stock> f;
if (result.size()-4 != 3) {
    for(int i1 = 3; i1 < (result.size()-3); i1+=2) {
        stock ab (" ", " ");
        ab.name = result[i1];
        ab.quantity = result[i1+1];
        f.push_back (ab);
        // cout << f[0].name << " ";
    }
    int n = ( result.size() - 6 )/2;
    quickSort (f, 0, n-1);
    for (int i = 0; i < f.size(); i++ ) {
        a.oc += f[i].name;
        a.oc += f[i].quantity;
    }
}
else {
    a.oc += result[3];
}

result[result.size()-2].erase(0, 1);
result[result.size()-3].erase(0, 1);
// cout << result[result.size()-2] << " ";
a.expiry = stoi(result[result.size()-1]);
a.quantity = stoi(result[result.size()-2]);
a.price = stoi (result[result.size()-3]);
a.transaction = 0;


    int i = find_linear_combination_buy(a.oc, buy_heap);
    int j = find_linear_combination_sell (a.oc, sell_heap);

if (a.order_type == "BUY") {
    // cout << "gha" << endl;
    // cout << i << " " << j << endl;
    if (j == -1) {
        if (i == -1) {
            // cout << "asda" << endl;
            MaxHeap y1;
            string h1 = " ";
            order_indicator_max max_order (y1, h1);
            max_order.buy.insert(a);
            max_order.order_name_buy = a.oc;
            buy_heap.push_back(max_order);
        }
        else {
            // cout << "Mama" << endl;
            buy_heap[i].buy.insert(a);
        }
    }
    else {
        // cout << "Hello" << endl;
        int t = 0;
        // buy_heap[i].buy.insert(a);
        // cout << sell_heap[j].sell.heap.size() << endl;

        while (sell_heap[j].sell.heap.size() != 0) {
            // cout << sell_heap[j].sell.heap[0].price << endl;
            if (a.price >= sell_heap[j].sell.heap[0].price ) {
                if (sell_heap[j].sell.heap[0].expiry == -1 || a.timestamp1 <= sell_heap[j].sell.heap[0].timestamp2) {
                    if ( sell_heap[j].sell.heap[0].quantity > a.quantity ) {
                        cout << a.client << " purchased " << a.quantity << " share of"<< sell_heap[j].sell.heap[0].oc << " from "<< sell_heap[j].sell.heap[0].client << " for $"<< sell_heap[j].sell.heap[0].price << "/share"<< endl;
                        Total_trade += a.quantity*sell_heap[j].sell.heap[0].price;
                        trade_count++;
                        // cout << X.size() << endl;
                        //                 if (X.size() == 0) {
                        //                     Client I1 (a.client, a.quantity, 0, -( a.quantity )*( sell_heap[i].sell.heap[0].price) );
                        //                     X.push_back(I1);
                        //                     cout << a.client << endl;
                        //                     Client I2 (sell_heap[i].sell.heap[0].client, 0, a.quantity, (a.quantity)*( sell_heap[i].sell.heap[0].price));
                        //                     X.push_back(I2);
                        //                     cout << sell_heap[i].sell.heap[0].client << endl;
                        //                 }
                        //                 else {
                        //                     int k;
                        //                     for (k = 0; k < X.size(); k++) {
                        //                         // cout << X[k].Client_name << " " << a.client << endl;
                        //                         if (X[k].Client_name == a.client) {
                        //                             X[k].bought += a.quantity;
                        //                             X[k].net_trans -= ( a.quantity)*( sell_heap[i].sell.heap[0].price);
                        //                             break;
                        //                         }
                        //                     }
                                            
                        //                     if (k == X.size()) {
                        //                         Client I1 (a.client, a.quantity, 0, -( a.quantity )*( sell_heap[i].sell.heap[0].price) );
                        //                         X.push_back(I1);
                        //                         cout << a.client << endl;
                        //                     }
            
                        //                     for (k = 0; k < X.size(); k++) {
                        //                         // cout << X[k].Client_name << " " << a.client << endl;
                        //                         if (X[k].Client_name == sell_heap[i].sell.heap[0].client) {
                        //                             X[k].sold += a.quantity;
                        //                             X[k].net_trans += ( a.quantity )*( sell_heap[i].sell.heap[0].price );
                        //                             break;
                        //                         }
                        //                     }
                        //                     if (k == X.size()) {
                        //                         Client I2 (sell_heap[i].sell.heap[0].client, a.quantity, 0, -( a.quantity )*( sell_heap[i].sell.heap[0].price) );
                        //                         X.push_back(I2);
                        //                         cout << sell_heap[i].sell.heap[0].client << endl;
                        //                     }
                        //                     cout << X.size() << endl;
                        //                 }

                        Num_trade += a.quantity;
                        sell_heap[j].sell.heap[0].quantity -= a.quantity;
                        break;
                    }
                    else {
                        if (sell_heap[j].sell.heap[0].quantity != 0) {
                            cout << a.client << " purchased " << sell_heap[j].sell.heap[0].quantity << " share of"<< sell_heap[j].sell.heap[0].oc << " from "<< sell_heap[j].sell.heap[0].client << " for $"<< sell_heap[j].sell.heap[0].price << "/share" << endl;
                            Total_trade += (sell_heap[j].sell.heap[0].quantity)*sell_heap[j].sell.heap[0].price;
                            trade_count++;
                            // cout << X.size() << endl;
                            //             if (X.size() == 0) {
                            //                 Client I1 (a.client, sell_heap[i].sell.heap[0].quantity, 0, -( sell_heap[i].sell.heap[0].quantity )*( sell_heap[i].sell.heap[0].price) );
                            //                 X.push_back(I1);

                            //                 Client I2 (sell_heap[i].sell.heap[0].client, 0, sell_heap[i].sell.heap[0].quantity, ( sell_heap[i].sell.heap[0].quantity)*( sell_heap[i].sell.heap[0].price));
                            //                 X.push_back(I2);
                            //                 cout << sell_heap[i].sell.heap[0].client << endl;
                            //             }
                            //             else{
                            //                     for (int u = 0; u < X.size(); u++) {
                            //                         cout << X[u].Client_name <<" bought "<< X[u].bought <<" and sold "<< X[u].sold <<" for a net transfer of $"<< X[u].net_trans<<endl;
                            //                     }
                            //                     int k;
                            //                 for (k = 0; k < X.size(); k++) {
                            //                     // cout << X[k].Client_name << " " << a.client << endl;
                            //                     if (X[k].Client_name == a.client) {
                            //                         X[k].bought += sell_heap[j].sell.heap[0].quantity;
                            //                         X[k].net_trans -= (sell_heap[j].sell.heap[0].quantity)*(sell_heap[i].sell.heap[0].price);
                            //                         break;
                            //                     }
                            //                 }
                                            
                            //                 if (k == X.size()) {
                            //                     Client I1 (a.client, sell_heap[i].sell.heap[0].quantity, 0, -( sell_heap[i].sell.heap[0].quantity )*( sell_heap[i].sell.heap[0].price) );
                            //                     X.push_back(I1);  
                            //                 }
                            //                 for (k = 0; k < X.size(); k++) {
                            //                     // cout << X[k].Client_name << " " << a.client << endl;
                            //                     if (X[k].Client_name == sell_heap[i].sell.heap[0].client) {
                            //                         X[k].sold += sell_heap[j].sell.heap[0].quantity;
                            //                         X[k].net_trans += (sell_heap[j].sell.heap[0].quantity)*(sell_heap[i].sell.heap[0].price);
                            //                         break;
                            //                     }
                            //                 }
                            //                 if (k == X.size()) {
                            //                     Client I2 (sell_heap[i].sell.heap[0].client, 0, sell_heap[i].sell.heap[0].quantity, ( sell_heap[i].sell.heap[0].quantity)*( sell_heap[i].sell.heap[0].price));
                            //                     X.push_back(I2);
                            //                     cout << sell_heap[i].sell.heap[0].client << endl;
                            //                 }
                            //                 cout << X.size() << endl;
                            //             }

                            int s = sell_heap[j].sell.heap[0].quantity;
                            Num_trade += sell_heap[j].sell.heap[0].quantity;
                            a.quantity -= s;
                            sell_heap[j].sell.heap[0].quantity = 0;

                        }
                        sell_heap[j].sell.extractMin1();
                        t--;
                        if (sell_heap[j].sell.heap.size() == 0 && a.quantity != 0) {
                            if (find_linear_combination_buy(a.oc, buy_heap) == -1) {
                            MaxHeap y1;
                            string h1 = " ";
                            order_indicator_max max_order (y1, h1);
                            max_order.buy.insert(a);
                            max_order.order_name_buy = a.oc;
                            buy_heap.push_back(max_order);
                            sell_heap.erase(sell_heap.begin() + j);
                            break;
                            }
                            else {
                                buy_heap[find_linear_combination_buy(a.oc, buy_heap)].buy.insert(a);
                                break;
                            }
                        }
                        else if (sell_heap[j].sell.heap.size() == 0 && a.quantity == 0) {
                            sell_heap.erase(sell_heap.begin() + j);
                            break;
                        }
                        continue;
                    }
                }
                else {
                    // cout << "kaka" << endl;
                    sell_heap[j].sell.extractMin1();
                        if (sell_heap[j].sell.heap.size() == 0 && a.quantity != 0) {
                            if (find_linear_combination_buy(a.oc, buy_heap) == -1) {
                            // cout << "cout" << endl;
                            MaxHeap y1;
                            string h1 = " ";
                            order_indicator_max max_order (y1, h1);
                            max_order.buy.insert(a);
                            max_order.order_name_buy = a.oc;
                            buy_heap.push_back(max_order);
                            sell_heap.erase( sell_heap.begin()+j );
                            break;
                            }
                            else {
                                buy_heap[find_linear_combination_buy(a.oc, buy_heap)].buy.insert(a);
                                break;
                            }
                        }
                        else if (sell_heap[j].sell.heap.size() == 0 && a.quantity == 0) {
                            sell_heap.erase(sell_heap.begin() + j);
                            break;
                        }
                    continue;
                }
            }
            else {
                // cout << "KLAEG" << endl;
                if (i == -1) {
                    MaxHeap y1;
                    string h1 = " ";
                    order_indicator_max max_order (y1, h1);
                    max_order.buy.insert(a);
                    max_order.order_name_buy = a.oc;
                    buy_heap.push_back(max_order);
                    break;
                }
                else {
                    buy_heap[i].buy.insert(a);
                    break;
                }
            }
        
        }

    }
}
else if (a.order_type == "SELL") {
    // cout << "Sad" << endl;
    // cout << i << " " << j << endl;
    if ( i == -1 ) {
        if ( j == -1) {
            MinHeap y2;
            string h2 = " ";
            order_indicator_min min_order (y2, h2);
            min_order.sell.insert1(a);
            min_order.order_name_sell = a.oc;
            sell_heap.push_back(min_order);
        }
        else {
            sell_heap[j].sell.insert1(a);
        }
    }
    else {
        int t = 0;
        // sell_heap[j].sell.insert1(a);
        while (buy_heap[i].buy.heap.size() != 0) {
            if (a.price <= buy_heap[i].buy.heap[0].price ) {
                if (buy_heap[i].buy.heap[0].expiry == -1 || a.timestamp1 <= buy_heap[i].buy.heap[0].timestamp2) {
                    if ( buy_heap[i].buy.heap[0].quantity > a.quantity ) {
                        cout << buy_heap[i].buy.heap[0].client << " purchased " << a.quantity << " share of"<< buy_heap[i].buy.heap[0].oc << " from "<< a.client << " for $"<< buy_heap[i].buy.heap[0].price << "/share"<< endl;
                        Total_trade += a.quantity*buy_heap[i].buy.heap[0].price;
                        trade_count++;
                        // cout << X.size() << endl;
                        //                 if (X.size() == 0) {
                        //                     Client I1 (buy_heap[i].buy.heap[0].client,  a.quantity, 0, -( a.quantity)*( buy_heap[i].buy.heap[0].price));
                        //                     X.push_back(I1);
                        //                     Client I2 ( a.client, 0,  a.quantity, ( a.quantity)*( buy_heap[i].buy.heap[0].price));
                        //                     X.push_back(I2);
                        //                 }
                        //                 else {
                        //                         int k;
                        //                     for (k = 0; k < X.size(); k++){
                        //                         cout << X[k].Client_name << " " << buy_heap[i].buy.heap[0].client << endl;
                        //                         if (X[k].Client_name == buy_heap[i].buy.heap[0].client) {
                        //                             X[k].bought +=  a.quantity;
                        //                             X[k].net_trans -= ( a.quantity)*( buy_heap[i].buy.heap[0].price);
                        //                             break;
                        //                         }
                        //                     }
                                            
                        //                     if (k == X.size()) {
                        //                         Client I1 (buy_heap[i].buy.heap[0].client,  a.quantity, 0, -( a.quantity)*( buy_heap[i].buy.heap[0].price));
                        //                         X.push_back(I1);
                        //                     }
                        //                     for (k = 0; k < X.size(); k++) {
                        //                         cout << X[k].Client_name << " " << buy_heap[i].buy.heap[0].client << endl;
                        //                         if (X[k].Client_name ==  a.client) {
                        //                             X[k].sold +=  a.quantity;
                        //                             X[k].net_trans += ( a.quantity)*( buy_heap[i].buy.heap[0].price);
                        //                             break;
                        //                         }
                        //                     }
                        //                     if (k == X.size()) {
                        //                         Client I2 ( a.client, 0,  a.quantity, ( a.quantity)*( buy_heap[i].buy.heap[0].price));
                        //                         X.push_back(I2);
                        //                     }
                        //                     cout << X.size() << endl;
                        //                 }
                        Num_trade += a.quantity;
                        buy_heap[i].buy.heap[0].quantity -= a.quantity;
                        break;
                    }
                    else {
                        if (buy_heap[i].buy.heap[0].quantity != 0) {
                            cout << buy_heap[i].buy.heap[0].client << " purchased " << buy_heap[i].buy.heap[0].quantity << " share of"<< buy_heap[i].buy.heap[0].oc << " from "<< a.client << " for $"<< buy_heap[i].buy.heap[0].price << "/share" << endl;
                            Total_trade += (buy_heap[i].buy.heap[0].quantity)*buy_heap[i].buy.heap[0].price;
                            trade_count++;
                            // cout << X.size() << endl;
                            //             if (X.size() == 0) {
                            //                 Client I1 (buy_heap[i].buy.heap[0].client,  buy_heap[i].buy.heap[0].quantity, 0, -( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price));
                            //                 X.push_back(I1);
                            //                 Client I2 ( a.client, 0,  buy_heap[i].buy.heap[0].quantity, ( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price));
                            //                 X.push_back(I2);
                            //             }
                            //             else {
                            //                     int k;
                            //                 for (k = 0; k < X.size(); k++){
                            //                     cout << X[k].Client_name << " " << buy_heap[i].buy.heap[0].client << endl;
                            //                     if (X[k].Client_name == buy_heap[i].buy.heap[0].client) {
                            //                         X[k].bought +=  buy_heap[i].buy.heap[0].quantity;
                            //                         X[k].net_trans -= ( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price);
                            //                         break;
                            //                     }
                            //                 }

                            //                 if ( k == X.size()) {
                            //                     Client I1 (buy_heap[i].buy.heap[0].client,  buy_heap[i].buy.heap[0].quantity, 0, -( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price));
                            //                     X.push_back(I1);
                            //                 }
                            //                 for (k = 0; k < X.size(); k++) {
                            //                     cout << X[k].Client_name << " " << a.client << endl;
                            //                     if (X[k].Client_name ==  a.client) {
                            //                         X[k].sold +=  buy_heap[i].buy.heap[0].quantity;
                            //                         X[k].net_trans += ( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price);
                            //                         break;
                            //                     }
                            //                 }
                            //                 if (k == X.size()) {
                            //                     Client I2 ( a.client, 0,  buy_heap[i].buy.heap[0].quantity, ( buy_heap[i].buy.heap[0].quantity)*( buy_heap[i].buy.heap[0].price));
                            //                     X.push_back(I2);
                            //                 }
                            //                 cout << X.size() << endl;
                            //             }
                            int s = buy_heap[i].buy.heap[0].quantity;
                            Num_trade += buy_heap[i].buy.heap[0].quantity;
                            a.quantity -= s;
                        }
                        buy_heap[i].buy.extractMax();
                        if (buy_heap[i].buy.heap.size() == 0 && a.quantity != 0) {
                            if (find_linear_combination_sell(a.oc, sell_heap) == -1) {
                            MinHeap y2;
                            string h2 = " ";
                            order_indicator_min min_order (y2, h2);
                            min_order.sell.insert1(a);
                            min_order.order_name_sell = a.oc;
                            sell_heap.push_back(min_order);
                            buy_heap.erase(buy_heap.begin() + i);
                            break;
                            }
                            else {
                                sell_heap[j].sell.insert1(a);
                                break;
                            }
                            }
                        else if (buy_heap[i].buy.heap.size() == 0 && a.quantity == 0) {
                            buy_heap.erase(buy_heap.begin() + i);
                            break;
                        }
                        continue;
                    }
                }
                else {
                    buy_heap[i].buy.extractMax();
                    if (buy_heap[i].buy.heap.size() == 0 && a.quantity != 0) {
                        if (find_linear_combination_sell(a.oc, sell_heap) == -1) {
                        MinHeap y2;
                        string h2 = " ";
                        order_indicator_min min_order (y2, h2);
                        min_order.sell.insert1(a);
                        min_order.order_name_sell = a.oc;
                        sell_heap.push_back(min_order);
                        buy_heap.erase(buy_heap.begin() + i);
                        break;
                        }
                        else {
                            sell_heap[j].sell.insert1(a);
                            break;
                        }
                        }
                    else if (buy_heap[i].buy.heap.size() == 0 && a.quantity == 0) {
                        buy_heap.erase(buy_heap.begin() + i);
                        break;
                    }  
                    continue;
                }
            }
            else {
                // cout <<"yak" << endl;
                if (j == -1) {
                    // cout << "jash"<< endl;
                    MinHeap y2;
                    string h2 = " ";
                    order_indicator_min min_order (y2, h2);
                    min_order.sell.insert1(a);
                    min_order.order_name_sell = a.oc;
                    sell_heap.push_back(min_order);
                    break;
                }
                else {
                    sell_heap[j].sell.insert1(a);
                    break;
                }
            }
            t++;
        }

    }
}


// if (a.order_type == "BUY") {
//     if (i == -1) {
//         MaxHeap y1;
//         string h1 = " ";
//         order_indicator_max max_order (y1, h1);
//         max_order.buy.insert(a);
//         max_order.order_name_buy = a.oc;
//         buy_heap.push_back(max_order);
//     }
//     else {
//         buy_heap[i].buy.insert(a);
//     }
// }
// else {
//     if (j == -1) {
//         MinHeap y2;
//         string h2 = " ";
//         order_indicator_min min_order (y2, h2);
//         min_order.sell.insert1(a);
//         min_order.order_name_sell = a.oc;
//         sell_heap.push_back(min_order);
//     }
//     else {
//         sell_heap[j].sell.insert1(a);
//     }
// }
// j = find_linear_combination_sell (a.oc, sell_heap);
// cout << buy_heap.size() << " " << sell_heap.size() << " " << endl;
    // MaxHeap y1;
    // string h1 = " ";
    // order_indicator_max max_order (y1, h1);
    // max_order.buy.insert(a);
    // max_order.order_name_buy = a.oc;
    // buy_heap.push_back(max_order);
    // if (sell_heap.size() != 0) {
    //     cout << sell_heap[0].sell.heap[0].quantity << endl;
    //     sell_heap[j].sell.extractMin1();
    //     sell_heap.erase( sell_heap.begin()+j );
    //     cout << sell_heap.size() << endl;
    //     MinHeap y2;
    //     string h2 = " ";
    //     order_indicator_min min_order (y2, h2);
    //     min_order.sell.insert1(a);
    //     min_order.order_name_sell = a.oc;
    //     sell_heap.push_back(min_order);
    //     cout << sell_heap.size() << endl;
    //     cout << sell_heap[0].sell.heap[0].quantity << endl;
    // }
// for (int i = 0; i < buy_heap.size(); i++) {
//    cout << buy_heap[i].buy.heap.size();
//     for (int j = 0; j < buy_heap[i].buy.heap.size(); j++) {
        
//         cout << buy_heap[i].buy.heap[j].oc << " " << buy_heap[i].buy.heap[j].price << " " << buy_heap[i].buy.heap[j].quantity << " " << buy_heap[i].buy.heap[j].client << "BUY" <<endl;
//         buy_heap[i].buy.extractMax();
//         cout << buy_heap[i].buy.heap[j].oc << " " << buy_heap[i].buy.heap[j].price << " " << buy_heap[i].buy.heap[j].quantity << " " << buy_heap[i].buy.heap[j].client << "BUY" <<endl<<endl<<endl;
//     }
//     cout <<endl;
// }

// cout << endl << endl;

// for (int i = 0; i < sell_heap.size(); i++) {
//     cout << sell_heap[i].sell.heap.size();
//     for (int j = 0; j < sell_heap[i].sell.heap.size(); j++) {
//         cout << sell_heap[i].sell.heap[j].oc << " " << sell_heap[i].sell.heap[j].price << " " << sell_heap[i].sell.heap[j].timestamp1 << " " << sell_heap[i].sell.heap[j].client <<"END" <<endl;

//         sell_heap[i].sell.extractMin1();
//         cout << sell_heap[i].sell.heap.size();
//         cout << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].oc << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].price << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].timestamp1 << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].client <<"END" <<endl<<endl<<endl;
//     }
//     cout << endl;
// }





}



// for (int i = 0; i < buy_heap.size(); i++) {
//     for (int j = 0; j < buy_heap[i].buy.heap.size(); j++) {
//         cout << buy_heap[i].buy.heap[j].oc << " " << buy_heap[i].buy.heap[j].price << " " << buy_heap[i].buy.heap[j].quantity << " " << buy_heap[i].buy.heap[j].client << "BUY" << endl;
//         // buy_heap[i].buy.extractMax();
//         // cout << buy_heap[i].buy.heap[j].oc << " " << buy_heap[i].buy.heap[j].price << " " << buy_heap[i].buy.heap[j].timestamp1 << " " << buy_heap[i].buy.heap[j].client << "BUY" << endl ;
//     }
//     cout << endl;
// }

// cout << endl << endl;

// for (int i = 0; i < sell_heap.size(); i++) {
//     for (int j = 0; j < sell_heap[i].sell.heap.size(); j++) {
//         cout << sell_heap[i].sell.heap[j].oc << " " << sell_heap[i].sell.heap[j].price << " " << sell_heap[i].sell.heap[j].quantity << " " << sell_heap[i].sell.heap[j].client <<"END" << endl;

//     //     sell_heap[i].sell.extractMin1();
//     //    // cout << sell_heap[i].sell.heap.size();
//     //     cout << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].oc << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].price << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].timestamp1 << " " << sell_heap[i].sell.heap[sell_heap[i].sell.heap.size()].client <<"END";
//     }
//     cout << endl;
// }



        cout << "---End of Day---" << endl;
        //  cout << "Total Amount of Money Transferred: "<< Total_trade << endl;
        //  cout << "Number of Completed Trades: "<< trade_count << endl;
        //  cout << "Number of Shares Traded: "<< Num_trade << endl;
        //  cout << X.size() << endl;
        //  for (int i = 0; i < X.size(); i++) {
        //     cout << X[i].Client_name <<" bought "<< X[i].bought <<" and sold "<< X[i].sold <<" for a net transfer of $"<< X[i].net_trans<<endl; }

}
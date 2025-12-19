#include "receiver.h"
#include <vector>
#include <string>
using namespace std;

struct stock_trade
{
    string stock_name;
    int stock_value;
    int b_no_trd;
    string b;
    int s_no_trd;
    string s;
    stock_trade(string stock_name, int stock_value, int b_no_trd, string b, int s_no_trd, string s) : stock_name(stock_name), stock_value(stock_value), b_no_trd(b_no_trd), b(b), s_no_trd(s_no_trd), s(s) {}
};

int finding_stock (vector<stock_trade> stocks, string current_stock, int value) {
    int i = 0;
    while (i<stocks.size()) {
        if (stocks[i].stock_name == current_stock) {
            return i;
        }
        i++;
    }
    return -1;
}

void convert_negative (int& value, string& msg) {
    if (value < 0) {
        if (msg == "b") {
            msg = "s";
        }
        else if (msg == "s") {
            msg = "b";
        }
        value = -value;
    }
}


void convert (string& out, string msg) {
    if (msg == "b") {
    out = "s";
    }
    else if (msg == "s") {
    out = "b";
    }
}


int check_ineq (int b_no_tr, string b, int s_no_tr, string s, int prev, int val, string type) {
    if (type == "b") {
        if (val > b_no_tr || b == "empty") {
            if (val != s_no_tr || s == "empty") {
                if (val <= prev) {
                    return -1;
                }
                else {
                    return 1;
                }
            }
            else if (val == s_no_tr) {
                return 0;
            }
        }
        
        else {
            return -2;
        }
    }
    else if (type == "s") {
        if (val < s_no_tr || s == "empty") {
            if (val != b_no_tr  || b == "empty") {
                if (val >= prev) {
                    return -4;
                }
                else {
                    return 4;
                }
            }
            else if (val == b_no_tr) {
                return -3;
            }
        }
        else {
            return -5;
        }
    }
    return 100;
}



int main(int argc, char** argv) {

    
    
    Receiver rcv;
     //sleep(5);
    bool found_dollar = false;
    string message = rcv.readIML();
    while(!found_dollar){
        string message1 = rcv.readIML();
        message.append(message1);
        if(message.find('$')!=std::string::npos){
            found_dollar = true;
        }
    }
    rcv.terminate();
    char j = argv[1][0];
    if (j == '1') {
        vector <string> msg;
    vector <string> out;
    string ab;
    vector <stock_trade> p;
    
    // stringstream linestream(message);
    // cout << message;
    // cout << message[0];
    // cout << message.size();
    
    vector<string> result;
    string currentToken;

    auto ch = message.begin();
    while (ch != message.end()) {
        if ( *ch == '#') {
            result.push_back(currentToken);
            currentToken.clear();
            int value = stoi(result[1]);
            int index = finding_stock (p, result[0], value);
            // cout << index;
            // convert_negative (value, result[2]);
            result[1] = to_string(value);
        
            if (index == -1) {
                // cout << result[0];
                stock_trade incom (result[0], value, 0, "empty", 0, "empty");
                p.push_back(incom);
                out.push_back(result[0]);
                out.push_back(result[1]);
                convert (ab, result[2]);
                out.push_back(ab);
             }
            else if (index != -1) {
                int check = check_ineq (p[index].b_no_trd, p[index].b, p[index].s_no_trd, p[index].s, p[index].stock_value, value, result[2]);
                // cout << check << endl;
                    if ( check == 0 ) {
                        p[index].s = "empty";
                        p[index].b = "empty";
                        out.push_back ("No Trade");
                    }
                    else if ( check == -1 ) {
                        p[index].b = "ne";
                        p[index].b_no_trd = value;
                        // cout << p[index].b_no_trd << endl;
                        out.push_back ("No Trade");
                    }
                    else if ( check == 1 ) {
                        p[index].b = "empty";
                        p[index].stock_value = value;
                        out.push_back(result[0]);
                        out.push_back(result[1]);
                        convert (ab, result[2]);
                        out.push_back(ab);
                    }
                    else if ( check == -2 ) {
                        // p[index].b = "empty";
                        out.push_back ("No Trade");
                    }
                    else if ( check == -4 ) {
                        p[index].s = "ne";
                        p[index].s_no_trd = value;
                        out.push_back ("No Trade");
                    }
                    else if ( check == 4 ) {
                        p[index].s = "empty";
                        p[index].stock_value = value;
                        out.push_back(result[0]);
                        out.push_back(result[1]);
                        convert (ab, result[2]);
                        out.push_back(ab);
                    }
                    else if ( check == -3 ) {
                        p[index].b = "empty";
                        p[index].s = "empty";
                        out.push_back ("No Trade");
                    }
                    else if ( check == -5 ) {
                        // p[index].s = "empty";
                        out.push_back ("No Trade");
                    }
                }

                
            
            // cout << out.size() << endl;
            if (out[0] == "No Trade") {
                cout << "No Trade" << endl;
                out.pop_back();
            }
            else {
                cout << out[0] << " " << out[1] << " " << out[2] << endl;
                out.pop_back();
                out.pop_back();
                out.pop_back();
            }

            
            ch = ch + 2;
            result.pop_back();
            result.pop_back();
            result.pop_back();
        }
        
        else {
        if (*ch != ' ' && *ch != '#') {
            // If the character is not a space, append it to the current token
            currentToken += *ch;
        } else {
            // If the character is a space, add the current token to the result vector
            if (!currentToken.empty()) {
                result.push_back(currentToken);
                currentToken.clear();
            }
        }
        ch++;
        }
    }

    // Add the last token if the input string doesn't end with a space
    if (!currentToken.empty()) {
        result.push_back(currentToken);
    }

    return 0;
       
    }
    if (j == '2') {
        
    }



     rcv.terminate();
    }
   


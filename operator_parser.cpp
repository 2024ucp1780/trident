#include <iostream>
using namespace std;

class Parser {
    //     +   *   i   $
    char T[4][4] = {
        {'>', '<', '<', '>'},  
        {'>', '>', '<', '>'},  
        {'>', '>', ' ', '>'},  
        {'<', '<', '<', '='}   
    };

    string s = "+*i$";

    int pos(char c) {
        return s.find(c);
    }

    char topTerminal(string st) {
        for (int i = st.size() - 1; i >= 0; i--)
            if (st[i] != 'E')
                return st[i];

        return '$';
    }

public:
   void table() {
   cout << "\n  + * i $\n";

   for (int i = 0; i < 4; i++) {
      cout << s[i] << " ";

   for (int j = 0; j < 4; j++)
       cout << T[i][j] << " ";

      cout << endl;
        }
    }



void parse(string input) {


input += "$";

string st = "$";
int i = 0;

cout << "\nStack\tInput\tAction\n";
        
        

while (true) {
char a = topTerminal(st);
char b = input[i];

// Accept
if (st == "$E" && b == '$') {
cout << st << "\t" << input.substr(i)
<< "\tACCEPT\n";
break;
}



// E -> i
if (st.back() == 'i') {
st.back() = 'E';

cout << st << "\t" << input.substr(i)
<< "\tREDUCE\n";
}



// E -> E+E or E*E
else if (st.size() >= 3 &&

st[st.size()-3] == 'E' &&
st[st.size()-2] == '+' ||
st[st.size()-2] == '*') &&
st.back() == 'E') {

st.erase(st.size() - 3);
st += 'E';

cout << st << "\t" << input.substr(i)
<< "\tREDUCE\n";
            }


// Shift
 else if (T[pos(a)][pos(b)] == '<') {
st += b;
i++;

cout << st << "\t" << input.substr(i)
<< "\tSHIFT\n";
}




// Reject
else {
cout << st << "\t" << input.substr(i)
<< "\tREJECT\n";
break;
}


}

}



};



int main() {
    Parser p;

    p.table();

    string input;
    cout << "\nEnter expression (use i): ";
    cin >> input;

    p.parse(input);

    return 0;
}

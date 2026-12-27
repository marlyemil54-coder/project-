#include <iostream>
#include <string>
#include <cmath>
using namespace std;
#include "complex.h"
#include "matrix.h"
#include <vector>
#include <cstdlib>

class MatrixParser {
private:
	bool parseElement(string token, float& real, float& imag) {
		//size_t is used to store unsigned integer so we used it here because the position is always a positive integer.
		size_t ipos;
		size_t signpos = string::npos; ///////////////////// Goz2 el initialization da gemini ely 2alo //////////////////////////
		real = 0;
		imag = 0;
		string realstr, imagstr;

		if (token.empty())
			return false;
		ipos = token.find('i');

		if (ipos == string::npos) {
			real = atof(token.c_str());
			imag = 0;
			return true;
		}
		else if (ipos == token.length() - 1) {

			for (int i = 1;i < token.length();i++) {
				if (token[i] == '+' || token[i] == '-') {
					signpos = i;
					break;
				}
			}
		}
		else
			return false;

		if (signpos == string::npos) {
			real = 0;
			imagstr = token.substr(0, ipos);
			if (imagstr.empty() || imagstr == "+")
				imag = 1;
			else if (imagstr == "-")
				imag = -1;
			else
				imag = atof(imagstr.c_str());
			return true;
		}
		else {
			realstr = token.substr(0, signpos);
			real = atof(realstr.c_str());

			imagstr = token.substr(signpos, ipos - signpos);
			if (imagstr == "+")
				imag = 1;
			else if (imagstr == "-")
				imag = -1;
			else
				imag = atof(imagstr.c_str());
			return true;
		}
	}


public:
	bool parsematrix(string input, matrix& result) {
		if (input.empty() || input.front() != '[' || input.back() != ']')
			return false;
		else {
			input.erase(0, 1);
			input.pop_back();
		}

		vector <complex> data;
		int rows = 0;
		int cols = 0;
		int currentCols = 0;
		string token = "";
		input += ';'; /////////////////////////////////////////////////////////////////////////////   

		for (size_t i = 0; i < input.length(); i++) {
			char ch = input[i];

			if (ch == ' ' || ch == ';') {
				if (!token.empty()) {
					float r = 0, im = 0;
					if (!parseElement(token, r, im)) {
						return false;
					}
					data.push_back(complex(r, im));
					currentCols++;
					token = "";
				}
				if (ch == ';' && currentCols > 0) {
					if (rows == 0) {
						cols = currentCols;
					}
					else if (currentCols != cols) {
						return false;
					}
					rows++;
					currentCols = 0;
				}
			}
			else {
				token += ch;
			}
		}
		if (rows > 0 && cols > 0 && rows <= 100 && cols <= 100) {
			result = matrix(rows, cols, data);
			return true;
		}
		else
			return false;

	}
};
int main() {
    MatrixParser parser;
    string inputA, op, inputB;
    matrix A, B, res;

    auto trim = [](string& s) {
        while (!s.empty() && (s.back() == ' ' || s.back() == '\r' || s.back() == '\t')) s.pop_back();
        while (!s.empty() && (s.front() == ' ' || s.front() == '\r' || s.front() == '\t')) s.erase(0, 1);
        };

    auto readLine = [&](string& out) -> bool {
        do {
            if (!getline(cin, out))
                return false;
            trim(out);
        } while (out.empty());
        return true;
        };

    // 1. Read Matrix A
    if (!readLine(inputA) || !parser.parsematrix(inputA, A)) {
        cout << "ERROR";
        return 0;
    }

    // 2. Read Operator (+, -, *, /, ^, T, D, I)
    if (!readLine(op)) {
        cout << "ERROR";
        return 0;
    }

    // 3. Binary Matrix Operations: +, -, *, /
    if (op == "+" || op == "-" || op == "*" || op == "/") {
        if (!readLine(inputB) || !parser.parsematrix(inputB, B)) {
            cout << "ERROR";
            return 0;
        }

        if (op == "+") {
            if (A.getRows() != B.getRows() || A.getCols() != B.getCols()) {
                cout << "ERROR";
                return 0;
            }
            res = A.add(B);
        }
        else if (op == "-") {
            if (A.getRows() != B.getRows() || A.getCols() != B.getCols()) {
                cout << "ERROR";
                return 0;
            }
            res = A.subtract(B);
        }
        else if (op == "*") {
            if (A.getCols() != B.getRows()) {
                cout << "ERROR";
                return 0;
            }
            res = A.multip(B);
        }
        else if (op == "/") {
            if (B.getRows() != B.getCols() || A.getCols() != B.getRows()) {
                cout << "ERROR";
                return 0;
            }
            res = A.div(B);
            if (res.getRows() == 0) {
                cout << "ERROR";
                return 0;
            }
        }

        cout << res.toString();
    }
    // 4. Power Operation: ^
    else if (op == "^") {
        if (A.getRows() != A.getCols()) {
            cout << "ERROR";
            return 0;
        }

        string pStr;
        if (!readLine(pStr)) {
            cout << "ERROR";
            return 0;
        }

        for (size_t i = 0; i < pStr.length(); i++) {
            if (!isdigit(pStr[i])) {
                cout << "ERROR";
                return 0;
            }
        }
        int p = atoi(pStr.c_str());
        if (p <= 0) {
            cout << "ERROR";
            return 0;
        }

        res = A.pow(p);
        if (res.getRows() == 0) {
            cout << "ERROR";
            return 0;
        }
        cout << res.toString();
    }
    // 5. Transpose: T
    else if (op == "T") {
        res = A.tran();
        if (res.getRows() == 0) {
            cout << "ERROR";
            return 0;
        }
        cout << res.toString();
    }
    // 6. Determinant: D
    else if (op == "D") {
        if (A.getRows() != A.getCols()) {
            cout << "ERROR";
            return 0;
        }
        cout << A.det().toString();
    }
    // 7. Inverse: I
    else if (op == "I") {
        if (A.getRows() != A.getCols()) {
            cout << "ERROR";
            return 0;
        }
        res = A.inverse();
        if (res.getRows() == 0) {
            cout << "ERROR";
            return 0;
        }
        cout << res.toString();
    }
    // 8. Unknown operator
    else {
        cout << "ERROR";
        return 0;
    }
}
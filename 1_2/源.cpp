//问题1.2 ⾼精度⼩数运算（不需报告）
//输⼊两个⼩数，或两个整数，或⼀个⼩数和⼀个整数，每个数字的⻓度任意。将它们表
//示为 x 和 y。要求使⽤链表存储这两个数字，每个节点仅存储⼀个数字（或⼩数点）。要求
//实现⼀个类，⽀持加法、减法和乘法运算，即计算 x + y、x – y 和 x * y。
//测试⽤例：
//输⼊：
//x = 3.14159265358979323846, y = 0.5772156649015328
//输出：
//打印 x + y、x - y 和 x * y 的结果。

//#include<iostream>
//#include<string>
//#include<algorithm>
//#include<sstream>
//using namespace std;
//
//class HighPrecFloat;
//void strToFloat(HighPrecFloat& f, string s);
//class FloatListNode {
//	friend HighPrecFloat;
//private:
//	bool isPoint=false;
//	int value=0;
//	FloatListNode* prev;
//	FloatListNode* next;
//	FloatListNode(string s) {
//		if (s == ".") isPoint = true;
//		else {
//			stringstream ss(s);
//			ss >> value;
//		}
//		prev = nullptr; next = nullptr;
//	}
//};
//class HighPrecFloat {
//private:
//	FloatListNode* head;
//	FloatListNode* tail;
//	FloatListNode* point;
//	bool isNegative = false;
//	int frontLen = 0;
//	int behindLen = 0;
//
//public:
//	HighPrecFloat(bool neg=true) :head(nullptr), tail(nullptr),point(nullptr),isNegative(neg) {};
//	~HighPrecFloat() {
//		//析构函数
//	}
//	void deleteFloat() {
//		FloatListNode* p = head->next;
//		while (p != nullptr) {
//			delete p->prev;
//			p = p->next;
//		}
//		delete p;
//	}
//	void insert(string s) {
//		FloatListNode* newNode = new FloatListNode(s);
//		if (head == nullptr) {
//			head = newNode;
//			tail = newNode;
//			frontLen++;
//			return;
//		}
//		if (newNode->isPoint) {
//			point = newNode;
//		}
//		tail->next = newNode;
//		newNode->prev = tail;
//		tail = newNode;
//		if (point != nullptr)
//			behindLen++;
//		else
//			frontLen++;
//	}
//	void print() {
//		if (head == nullptr)
//			cout << "空小数" << endl;
//		if (isNegative) cout << "-";
//		FloatListNode* p = head;
//		while (p != nullptr) {
//			if (p->isPoint)
//				cout << ".";
//			else
//				cout << p->value;
//			p = p->next;
//		}
//		cout << endl;
//	}
//	bool isSmallerThan(const HighPrecFloat& x)const {
//		if (frontLen > x.frontLen) return false;
//		else if (frontLen < x.frontLen) return true;
//		else {
//			FloatListNode* p1 = head;
//			FloatListNode* p2 = x.head;
//			while (p1 != nullptr && p2 != nullptr) {
//				if (p1->value > p2->value) return false;
//				else if (p1->value < p2->value) return true;
//				p1 = p1->next; p2 = p2->next;
//			}
//			return false;
//		}
//	}
//	HighPrecFloat operator+(const HighPrecFloat& x) const {
//		HighPrecFloat result = HighPrecFloat();
//		string resultStr = "";
//		FloatListNode* p1 = tail;
//		FloatListNode* p2 = x.tail;
//		int behindDeff = behindLen - x.behindLen;
//		for (int i = 0; i < fabs(behindDeff); i++) {
//			if (behindDeff > 0) {
//				resultStr = to_string(p1->value) + resultStr;
//				p1 = p1->prev;
//			}
//			else {
//				resultStr = to_string(p2->value) + resultStr;
//				p2 = p2->prev;
//			}
//		}
//		int carry = 0;
//		while (p1 != nullptr&&p2!=nullptr) {
//			if (p1 == point) {
//				resultStr = "." + resultStr;
//				p1 = p1->prev; p2 = p2->prev;
//				continue;
//			}
//			int result = p1->value + p2->value;
//			resultStr = to_string(carry + result / 10) + resultStr;
//			if (result >= 10) carry = 1;
//			else carry = 0;
//			p1 = p1->prev;
//			p2 = p2->prev;
//		}
//		while (p1 != nullptr) {
//			resultStr = to_string(carry + p1->value) + resultStr;
//			p1 = p1->prev;
//			carry = 0;
//		}
//		while (p2 != nullptr) {
//			resultStr = to_string(carry + p2->value) + resultStr;
//			p2 = p2->prev;
//			carry = 0;
//		}
//		strToFloat(result, resultStr);
//		return result;
//	}
//	HighPrecFloat operator-(const HighPrecFloat& x) const {
//		static HighPrecFloat result = HighPrecFloat();
//		if (isSmallerThan(x)) {
//			result.isNegative = true;
//			return x - this;
//		}
//		string resultStr = "";
//		FloatListNode* p1 = tail;
//		FloatListNode* p2 = x.tail;
//		int behindDeff = behindLen - x.behindLen;
//		int carry = 0;
//		for (int i = 0; i < fabs(behindDeff); i++) {
//			if (behindDeff > 0) {
//				resultStr = to_string(p1->value) + resultStr;
//				p1 = p1->prev;
//			}
//			else {
//				if (p2 == x.tail) resultStr = to_string(10 - p2->value) + resultStr;
//				else resultStr = to_string(9 - p2->value) + resultStr;
//				p2 = p2->prev;
//				carry = -1;
//			}
//		}
//
//		while (p1 != nullptr && p2 != nullptr) {
//			if (p1 == point) {
//				resultStr = "." + resultStr;
//				p1 = p1->prev; p2 = p2->prev;
//				continue;
//			}
//			int result = p1->value - p2->value;
//			if (result+carry > 0) {
//				resultStr = to_string(carry + result) + resultStr;
//				carry = 0;
//			}
//			else {
//				resultStr = to_string(carry + result+10) + resultStr;
//				carry = -1;
//			}
//			p1 = p1->prev;
//			p2 = p2->prev;
//		}
//		while (p1 != nullptr) {
//			if (carry + p1->value > 0) {
//				resultStr = to_string(carry + p1->value) + resultStr;
//				carry = 0;
//			}
//			else {
//				resultStr = to_string(carry + p1->value+10) + resultStr;
//				carry = -1;
//			}
//			p1 = p1->prev;
//		}
//		strToFloat(result, resultStr);
//		return result;
//	}
//	HighPrecFloat operator*(const HighPrecFloat& x) const {
//		HighPrecFloat finalResult = HighPrecFloat();
//		FloatListNode* p1 = x.point;
//		FloatListNode* p2 = tail;
//		string resultStr = "";
//		int Step=0;
//		int pointPos = 0;
//		int carry = 0;
//		for (int i = 0; i < x.frontLen; i++) {
//			p1 = p1->prev;
//			int num = p1->value;
//			while (p2 != nullptr) {
//				if (p2->isPoint) {
//					resultStr = "." + resultStr;
//					pointPos = 0;
//					continue;
//				}
//				resultStr = to_string((carry+num * p2->value) / 10) + resultStr;
//				carry = num * p2->value % 10;
//				pointPos++;
//			}
//			if (carry != 0) {
//				resultStr = to_string(carry) + resultStr;
//				carry = 0;
//				pointPos++;
//			}
//			resultStr.erase(pointPos);
//			resultStr.insert(pointPos + Step, ".");
//			HighPrecFloat result = HighPrecFloat();
//			strToFloat(result, resultStr);
//			finalResult = finalResult + result;
//			result.deleteFloat();
//			resultStr.clear();
//			Step++;
//		}
//
//
//		p1 = x.point;
//		p2 = tail;
//		Step = -1;
//		pointPos = 0;
//		carry = 0;
//		for (int i = 0; i < x.behindLen; i++) {
//			p1 = p1->next;
//			int num = p1->value;
//			while (p2 != nullptr) {
//				if (p2->isPoint) {
//					resultStr = "." + resultStr;
//					pointPos = 0;
//					continue;
//				}
//				resultStr = to_string((carry + num * p2->value) / 10) + resultStr;
//				carry = num * p2->value % 10;
//				pointPos++;
//			}
//			if (carry != 0) {
//				resultStr = to_string(carry) + resultStr;
//				carry = 0;
//				pointPos++;
//			}
//			resultStr.erase(pointPos);
//			resultStr.insert(pointPos + Step, ".");
//			HighPrecFloat result = HighPrecFloat();
//			strToFloat(result, resultStr);
//			finalResult = finalResult + result;
//			result.deleteFloat();
//			resultStr.clear();
//			Step--;
//		}
//		return finalResult;
//	}
//};
//
//void strToFloat(HighPrecFloat& f, string s) {
//	for (char c : s) {
//		if (c == '.' || (c >= '0' && c <= '9'))
//			f.insert(to_string(c));
//		else
//			cerr << "输入数据有误！";
//	}
//}
//
////以下为AI拟写的测试main函数
//int main() {
//	// 创建测试用例
//	HighPrecFloat x(false);  // 3.14159265358979323846
//	HighPrecFloat y(false);  // 0.5772156649015328
//
//	// 初始化x的值
//	strToFloat(x, "3.14159265358979323846");
//	// 初始化y的值
//	strToFloat(y, "0.5772156649015328");
//
//	// 计算并输出结果
//	cout << "x = 3.14159265358979323846" << endl;
//	cout << "y = 0.5772156649015328" << endl << endl;
//
//	cout << "x + y = ";
//	HighPrecFloat sum = x + y;
//	sum.print();
//
//	cout << "x - y = ";
//	HighPrecFloat diff = x - y;
//	diff.print();
//
//	cout << "x * y = ";
//	HighPrecFloat product = x * y;
//	product.print();
//
//	// 释放内存
//	x.deleteFloat();
//	y.deleteFloat();
//	sum.deleteFloat();
//	diff.deleteFloat();
//	product.deleteFloat();
//
//	return 0;
//}

#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <cstdlib>
using namespace std;

class HighPrecFloat;

class FloatListNode {
    friend HighPrecFloat;
private:
    bool isPoint;
    int value;
    FloatListNode* prev;
    FloatListNode* next;

    FloatListNode(char c) : isPoint(false), value(0), prev(nullptr), next(nullptr) {
        if (c == '.') {
            isPoint = true;
        }
        else {
            value = c - '0';
        }
    }
};

class HighPrecFloat {
    friend void strToFloat(HighPrecFloat& f, const string& s);
private:
    FloatListNode* head;
    FloatListNode* tail;
    FloatListNode* point;
    bool isNegative;
    int frontLen;
    int behindLen;

    void removeLeadingZeros() {
        if (!head || head->isPoint) return;

        while (head->next && !head->next->isPoint && head->value == 0) {
            FloatListNode* temp = head;
            head = head->next;
            head->prev = nullptr;
            delete temp;
            frontLen--;
        }

        if (frontLen == 1 && head->value == 0 && point) {
        }
    }

    void removeTrailingZeros() {
        if (!point || !tail) return;

        while (tail != point && tail->value == 0) {
            FloatListNode* temp = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;
            behindLen--;
        }

        if (behindLen == 0 && point) {
            FloatListNode* temp = point;
            if (point->prev) point->prev->next = point->next;
            if (point->next) point->next->prev = point->prev;
            if (head == point) head = point->next;
            if (tail == point) tail = point->prev;
            delete temp;
            point = nullptr;
            behindLen = 0;
        }
    }

    bool absIsSmallerThan(const HighPrecFloat& x) const {
        if (frontLen > x.frontLen) return false;
        else if (frontLen < x.frontLen) return true;
        else {
            FloatListNode* p1 = head;
            FloatListNode* p2 = x.head;

            while (p1 != point && p2 != x.point) {
                if (p1->value > p2->value) return false;
                else if (p1->value < p2->value) return true;
                p1 = p1->next;
                p2 = p2->next;
            }

            if (p1 == point && p2 != x.point) return true;
            if (p1 != point && p2 == x.point) return false;

            int maxBehind = max(behindLen, x.behindLen);
            for (int i = 0; i < maxBehind; i++) {
                if (p1 == point) p1 = p1->next;
                if (p2 == x.point) p2 = p2->next;

                int v1 = (p1 != nullptr) ? p1->value : 0;
                int v2 = (p2 != nullptr) ? p2->value : 0;

                if (v1 > v2) return false;
                else if (v1 < v2) return true;

                if (p1 != nullptr) p1 = p1->next;
                if (p2 != nullptr) p2 = p2->next;
            }

            return false;
        }
    }

    void copyFrom(const HighPrecFloat& other) {
        isNegative = other.isNegative;
        frontLen = 0;
        behindLen = 0;
        head = tail = point = nullptr;

        FloatListNode* curr = other.head;
        while (curr != nullptr) {
            insert(curr->isPoint ? '.' : (char)('0' + curr->value));
            curr = curr->next;
        }
    }

public:
    HighPrecFloat() : head(nullptr), tail(nullptr), point(nullptr), isNegative(false), frontLen(0), behindLen(0) {}
    HighPrecFloat(const HighPrecFloat& other) {
        copyFrom(other);
    }
    ~HighPrecFloat() {
        clear();
    }

    void clear() {
        FloatListNode* p = head;
        while (p != nullptr) {
            FloatListNode* next = p->next;
            delete p;
            p = next;
        }
        head = tail = point = nullptr;
        frontLen = 0;
        behindLen = 0;
        isNegative = false;
    }

    // 插入字符('0'-'9'或'.')
    void insert(char c) {
        FloatListNode* newNode = new FloatListNode(c);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            if (c == '.') {
                point = newNode;
            }
            else {
                frontLen++;
            }
            return;
        }

        if (newNode->isPoint) {
            if (point != nullptr) {
                delete newNode;
                return;
            }
            point = newNode;
        }

        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;

        if (point != nullptr && !newNode->isPoint) {
            behindLen++;
        }
        else if (!newNode->isPoint) {
            frontLen++;
        }
    }

    void print() const {
        if (head == nullptr) {
            cout << "0" << endl;
            return;
        }

        if (isNegative) cout << "-";

        FloatListNode* p = head;
        while (p != nullptr) {
            if (p->isPoint) {
                cout << ".";
            }
            else {
                cout << p->value;
            }
            p = p->next;
        }
        cout << endl;
    }
    HighPrecFloat& operator=(const HighPrecFloat& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    HighPrecFloat operator+(const HighPrecFloat& x) const {
        HighPrecFloat result;

        if (isNegative != x.isNegative) {
            HighPrecFloat temp(x);
            temp.isNegative = !temp.isNegative;
            return *this - temp;
        }

        result.isNegative = isNegative;

        FloatListNode* p1 = tail;
        FloatListNode* p2 = x.tail;

        int carry = 0;
        string tempResult;

        int diff = behindLen - x.behindLen;
        if (diff > 0) {
            for (int i = 0; i < diff; i++) {
                tempResult.push_back(p1->value + '0');
                p1 = p1->prev;
            }
        }
        else if (diff < 0) {
            for (int i = 0; i < -diff; i++) {
                tempResult.push_back(p2->value + '0');
                p2 = p2->prev;
            }
        }

        while (p1 != nullptr || p2 != nullptr) {
            if (p1 != nullptr && p1->isPoint) {
                p1 = p1->prev;
                continue;
            }
            if (p2 != nullptr && p2->isPoint) {
                p2 = p2->prev;
                continue;
            }

            int v1 = (p1 != nullptr) ? p1->value : 0;
            int v2 = (p2 != nullptr) ? p2->value : 0;

            int sum = v1 + v2 + carry;
            carry = sum / 10;
            tempResult.push_back((sum % 10) + '0');

            if (p1 != nullptr) p1 = p1->prev;
            if (p2 != nullptr) p2 = p2->prev;
        }

        if (carry > 0) {
            tempResult.push_back(carry + '0');
        }

        reverse(tempResult.begin(), tempResult.end());
        int pointPos = max(frontLen, x.frontLen) + (carry > 0 ? 1 : 0);
        if (max(behindLen, x.behindLen) > 0) {
            tempResult.insert(pointPos, ".");
        }

        strToFloat(result, tempResult);
        result.removeLeadingZeros();
        result.removeTrailingZeros();
        return result;
    }

    HighPrecFloat operator-(const HighPrecFloat& x) const {
        if (isNegative != x.isNegative) {
            HighPrecFloat temp(x);
            temp.isNegative = !temp.isNegative;
            return *this + temp;
        }

        HighPrecFloat result;
        bool swapOperands = false;
        if (isNegative) {
            swapOperands = !absIsSmallerThan(x);
            result.isNegative = !swapOperands;
        }
        else {
            swapOperands = absIsSmallerThan(x);
            result.isNegative = swapOperands;
        }

        const HighPrecFloat* pMinuend;
        const HighPrecFloat* pSubtrahend;

        if (swapOperands) {
            pMinuend = &x;
            pSubtrahend = this;
        }
        else {
            pMinuend = this;
            pSubtrahend = &x;
        }
        FloatListNode* p1 = pMinuend->tail;
        FloatListNode* p2 = pSubtrahend->tail;

        int borrow = 0;
        string tempResult;
        int diff = pMinuend->behindLen - pSubtrahend->behindLen;
        if (diff > 0) {
            for (int i = 0; i < diff; i++) {
                tempResult.push_back(p1->value + '0');
                p1 = p1->prev;
            }
        }
        else if (diff < 0) {
            for (int i = 0; i < -diff; i++) {
                tempResult.push_back('0');
                p2 = p2->prev;
            }
        }

        while (p1 != nullptr || p2 != nullptr) {
            if (p1 != nullptr && p1->isPoint) {
                p1 = p1->prev;
                continue;
            }
            if (p2 != nullptr && p2->isPoint) {
                p2 = p2->prev;
                continue;
            }

            int v1 = (p1 != nullptr) ? p1->value : 0;
            int v2 = (p2 != nullptr) ? p2->value : 0;

            v1 -= borrow;
            borrow = 0;

            if (v1 < v2) {
                v1 += 10;
                borrow = 1;
            }

            tempResult.push_back((v1 - v2) + '0');

            if (p1 != nullptr) p1 = p1->prev;
            if (p2 != nullptr) p2 = p2->prev;
        }

        reverse(tempResult.begin(), tempResult.end());
        int pointPos = pMinuend->frontLen;
        if (max(pMinuend->behindLen, pSubtrahend->behindLen) > 0) {
            tempResult.insert(pointPos, ".");
        }

        strToFloat(result, tempResult);
        result.removeLeadingZeros();
        result.removeTrailingZeros();
        if (result.frontLen == 1 && result.head->value == 0 &&
            result.behindLen == 0 && result.point == nullptr) {
            result.isNegative = false;
        }

        return result;
    }

    HighPrecFloat operator*(const HighPrecFloat& x) const {
        HighPrecFloat result;
        result.isNegative = (isNegative != x.isNegative);
        if ((frontLen == 1 && head->value == 0 && behindLen == 0) ||
            (x.frontLen == 1 && x.head->value == 0 && x.behindLen == 0)) {
            result.insert('0');
            return result;
        }
        string num1, num2;
        FloatListNode* p = head;
        while (p != nullptr) {
            if (!p->isPoint) num1 += (char)(p->value + '0');
            p = p->next;
        }

        p = x.head;
        while (p != nullptr) {
            if (!p->isPoint) num2 += (char)(p->value + '0');
            p = p->next;
        }
        int len1 = num1.size();
        int len2 = num2.size();
        string temp(len1 + len2, '0');

        for (int i = len1 - 1; i >= 0; i--) {
            int carry = 0;
            for (int j = len2 - 1; j >= 0; j--) {
                int product = (num1[i] - '0') * (num2[j] - '0') +
                    (temp[i + j + 1] - '0') + carry;
                temp[i + j + 1] = (product % 10) + '0';
                carry = product / 10;
            }
            temp[i] += carry;
        }
        int pointPos = frontLen + x.frontLen;
        int totalBehind = behindLen + x.behindLen;

        if (totalBehind > 0) {
            if (pointPos >= totalBehind) {
                temp.insert(pointPos - totalBehind + 1, ".");
            }
            else {
                string zeros(totalBehind - pointPos, '0');
                temp = "0." + zeros + temp;
            }
        }

        strToFloat(result, temp);
        result.removeLeadingZeros();
        result.removeTrailingZeros();
        return result;
    }
};


void strToFloat(HighPrecFloat& f, const string& s) {
    f.clear();
    int start = 0;

    if (s[0] == '-') {
        f.isNegative = true;
        start = 1;
    }

    bool hasPoint = false;
    for (int i = start; i < s.size(); i++) {
        if (s[i] == '.') {
            if (hasPoint) continue;
            hasPoint = true;
            f.insert(s[i]);
        }
        else if (isdigit(s[i])) {
            f.insert(s[i]);
        }
    }

    if (f.frontLen == 0 && f.behindLen == 0) {
        f.insert('0');
    }
}

int main() {
    string s1, s2;
    cout << "请输入第一个数: ";
    cin >> s1;
    cout << "请输入第二个数: ";
    cin >> s2;

    HighPrecFloat x, y;
    strToFloat(x, s1);
    strToFloat(y, s2);

    cout << "x + y = ";
    (x + y).print();

    cout << "x - y = ";
    (x - y).print();

    cout << "x * y = ";
    (x * y).print();

    return 0;
}
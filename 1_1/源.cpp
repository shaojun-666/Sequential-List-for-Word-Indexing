//问题1.1 单词索引
//给定⼀⻚英⽂⽂本，创建⼀个按字⺟顺序排序的单词索引列表。
/*输入英文文本，输出为以下格式字⺟:_单词1_单词2_单词3_...... ，
其中字⺟应为 A - Z 中的⼀个字⺟，且字⺟应按字⺟顺序从第⼀⾏到最后⼀⾏递增排列。此
外，后⾯的单词应具有与该字⺟相同的⾸字⺟，并且这些单词也应按升序进⾏字⺟排序。*/

#include<iostream>
#include<cctype>
#include<string>
#include<algorithm>

using namespace std;

class WordIndex;
char getFirstChar(string s);
char compare(char a, char b);
char compare(string a, string b);
void contentToIndex(WordIndex& index, string content);

class WordIndexNode {
friend WordIndex;
private:
	string word;
	char FirstChar;
	WordIndexNode* prev;
	WordIndexNode* next;
public:
	WordIndexNode(string w) :word(w), FirstChar(getFirstChar(w)), prev(nullptr), next(nullptr) {};
};

class WordIndex {
private:
	WordIndexNode* head;

public:
	WordIndex() :head(nullptr) {};
	~WordIndex() {
		WordIndexNode* current = head;
		while (current != nullptr) {
			WordIndexNode* next = current->next;
			delete current;
			current = next;
		}
		head = nullptr;
	}
	//void insert(string w) {
	//	if (head == nullptr) {
	//		WordIndexNode* newNode = new WordIndexNode(w);
	//		head = newNode;
	//		return;
	//	}
	//	WordIndexNode* p = head;
	//	WordIndexNode* pre = head;
	//	WordIndexNode* newNode = new WordIndexNode(w);
	//	while (p!= nullptr) {
	//		switch (compare(p->FirstChar, newNode->FirstChar)) {
	//		case '<':
	//			if (p->next == nullptr) pre = p;
	//			p = p->next; 
	//			if(p!=nullptr) pre = p->prev;
	//			break;
	//		case '>':
	//			if (p == head) {
	//				head = newNode;
	//				newNode->next = p;
	//				p->prev = newNode;
	//				return;
	//			}
	//			p->prev->next = newNode;
	//			newNode->prev = p->prev;
	//			newNode->next = p;
	//			p->prev = newNode;
	//			return;
	//		case '=':
	//			if (p->next == nullptr) {
	//				if (compare(p->word, w) == '>') {
	//					p->prev->next = newNode;
	//					newNode->prev = p->prev;
	//					newNode->next = p;
	//					p->prev = newNode;
	//					return;
	//				}
	//				else {
	//					p->next = newNode;
	//					newNode->prev = p;
	//					return;
	//				}
	//			}
	//			if (p->FirstChar != p->prev->FirstChar) {
	//				if (compare(p->word, w) == '>') {
	//					p->prev->next = newNode;
	//					newNode->prev = p->prev;
	//					newNode->next = p;
	//					p->prev = newNode;
	//					return;
	//				}
	//			}
	//			if ((compare(p->word, w) == '<' || compare(p->word, w) == '=') && (compare(p->next->word, w) == '>' || compare(p->next->word, w) == '=')) {
	//				newNode->next = p->next;
	//				p->next->prev = newNode;
	//				p->next = newNode;
	//				newNode->prev = p;
	//				return;
	//			}
	//			else {
	//				p = p->next;
	//				pre = p->prev;
	//				break;
	//			}
	//		}
	//	}
	//	pre->next = newNode;
	//	newNode->prev = pre;
	//	return;
	//}
	void insert(string w) {
		WordIndexNode* newNode = new WordIndexNode(w);
		if (head == nullptr) { 
			head = newNode;
			return;
		}
		if (compare(newNode->FirstChar, head->FirstChar) == '<' ||
			(compare(newNode->FirstChar, head->FirstChar) == '=' && compare(newNode->word, head->word) == '<')) {
			newNode->next = head;
			head->prev = newNode;
			head = newNode;
			return;
		}
		WordIndexNode* p = head;
		while (p->next != nullptr) {
			if (compare(p->next->FirstChar, newNode->FirstChar) == '>') {
				break;
			}
			if (compare(p->next->FirstChar, newNode->FirstChar) == '=') {
				if (compare(p->next->word, newNode->word) == '>') {
					break;
				}
			}
			p = p->next;
		}
		newNode->next = p->next;
		if (p->next != nullptr) {
			p->next->prev = newNode;
		}
		p->next = newNode;
		newNode->prev = p;
	}
	void printIndex() {
		if (head == nullptr)
			cerr << "空表！";
		WordIndexNode* p = head;
		while (p != nullptr) {
			if (p == head) {
				cout << p->FirstChar << ": " << p->word;
				p = p->next;
				continue;
			}
			if (p->FirstChar != p->prev->FirstChar) {
				cout << "\n" << p->FirstChar << ": " << p->word;
				p = p->next;
				continue;
			}
			else {
				cout << " " << p->word;
				p = p->next;
				continue;
			}
		}
	}
};

char getFirstChar(string s) {
	return toupper(s[0]);
}
char compare(char a, char b) {
	if (a < b) return '<';
	else if (a > b) return '>';
	else return '=';
}
char compare(string a, string b) {
	int len = min(a.length(), b.length());
	for (int i = 0; i < len; i++) {
		if (toupper(a[i]) < toupper(b[i])) return '<';
		else if (toupper(a[i]) > toupper(b[i])) return '>';
		else continue;
	}
	if (a.length() < b.length()) return '<';
	else if (a.length() > b.length()) return '>';
	else return '=';
}
void contentToIndex(WordIndex& index, string content) {
	string result = "";
	int len = content.length();
	for (int i = 0; i < len; i++) {
		if (isalpha(content[i])) {
			result += content[i];
		}
		else {
			if (!result.empty()) {
				index.insert(result);
				result = "";
			}
		}
	}
	if (!result.empty()) {
		index.insert(result);
	}
}



//以下是AI生成的测试函数，用于测试上面的代码
int main() {
	// 创建测试文本
	string testContent = "Hello world! This is a test."
		"An example of how the word index works."
		"Hello again, world. This is another example.";
	// 创建索引对象
	WordIndex index;
	// 将文本内容转换为索引
	contentToIndex(index, testContent);
	// 打印索引结果
	cout << "单词索引结果：" << endl;
	index.printIndex();
	cout << endl;
	return 0;
}
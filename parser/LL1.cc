#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <sstream>

using namespace std;

//class Symbol {
//
//public:
//  virtual bool isEpsilon() const { return false; }
//  virtual bool isTerminator() const = 0;
//
//  const string& getName() const { return name; }
//private:
//  string name;
//};
//
//
//class SymbolManager {
//public:
//  bool contains(const string &name) const {
//    return symbols.find(name) != symbols.end();
//  }
//
//  const Symbol* const get(const string &name) const {
//    const auto &p = symbols.find(name);
//    if (p == symbols.end()) {
//      return nullptr;
//    }
//    return p->second.get();
//  }
//
//
//
//private:
//  static int id;
//  unordered_map<string, unique_ptr<Symbol>> symbols;
//};
//
//int SymbolManager::id = 0;
//
//
//class Terminator : public Symbol {
//public:
//
//
//private:
//  string id;
//};
//
//class NonTerminator : public Symbol {
//
//};
//
//
//class LL1Table {
//
//};
//
//class Rule {
//public:
//  void setLeft(unique_ptr<NonTerminator> p) {
//    lhs = std::move(p);
//  }
//
//  void appendRight(unique_ptr<Symbol> sym) {
//  }
//private:
//  unique_ptr<NonTerminator> lhs;
//  vector<unique_ptr<Symbol>> rhs;
//};
//
//class Rules {
//
//public:
//  pair<bool, string> Parse(const string &input);
//  LL1Table Construct();
//};
//
//pair<bool, string> Rules::Parse(const string &input) {
//  pair<bool, string> ret;
//  ret.first = false;
//
//
//  return ret;
//}
//
//LL1Table Rules::Construct() {
//
//}

enum TokenType {
  Tk_ID,
  Tk_ASSIGN,
  Tk_SEMI,
  Tk_Const,
  Tk_EOF,
  Tk_ERR
};

class Token {
public:
  Token() : type(Tk_EOF) {}

  Token(TokenType t, string n) : type(t), name(std::move(n)) {}

  const string &getName() const { return name; }

  void setName(string n) {
    name = std::move(n);
  }

  void setType(TokenType t) {
    type = t;
  }

  TokenType getType() const { return type; }

private:
  TokenType type;
  string name;
};

struct ErrorMsg {
  string msg;
  int line, column;

  ErrorMsg() {}

  ErrorMsg(string s, int l, int c) : msg(std::move(s)), line(l), column(c) {}

  string toString() const {
    return msg + " at (" + to_string(line) + ", " + to_string(column) + ")";
  }
};

class Lexer {
public:
  Lexer(const string &s) : input(s), pos(0) {}

  Token nextToken();

  const ErrorMsg &getErrorMessage() const { return errMessage; }

  void setErrorMessage(ErrorMsg e) { errMessage = std::move(e); }

private:
  void advance();

  void handleAssign(Token &tk);

  void handleID(Token &tk);

  void handleConst(Token &tk);

  void recover();

private:
  const string &input;
  string::size_type pos;
  int line, column;

  ErrorMsg errMessage;
};

Token Lexer::nextToken() {
  Token tk;
  string s;
  char ch;
  const auto sz = input.size();

  while (pos < sz && isspace(input[pos])) {
    advance();
  }
  if (pos == input.size()) {
    return tk;
  }

  ch = input[pos];

  if (isalpha(ch)) {
    handleID(tk);
  } else if (ch == ':') {
    handleAssign(tk);
  } else if (ch == ';') {
    advance();
    tk.setType(Tk_SEMI);
  } else if (ch == '\'') {
    handleConst(tk);
  }

  return tk;
}

void Lexer::handleID(Token &tk) {
  const auto sz = input.size();
  string name;

  name.push_back(input[pos]);
  advance();

  while (pos < sz && (isalnum(input[pos]) || input[pos] == '_')) {
    name.push_back(input[pos]);
    advance();
  }

  tk.setType(Tk_ID);
  tk.setName(name);
}

void Lexer::handleAssign(Token &tk) {
  const auto sz = input.size();
  int startLine = line, startColumn = column;
  advance();

  if (pos + 1 >= sz || input[pos] != ':' || input[pos + 1] != '=') {
    tk.setType(Tk_ERR);
    ErrorMsg err("incomplete ::= ", startLine, startColumn);
    setErrorMessage(err);
    recover();
  } else {
    advance();
    advance();
    tk.setType(Tk_ASSIGN);
  }
}

void Lexer::handleConst(Token &tk) {

  const auto sz = input.size();
  int startLine = line, startColumn = column;
  string str;

  advance();

  while (pos < sz && input[pos] != '\'') {
    str.push_back(input[pos]);
    advance();
  }

  if (pos == sz) {
    tk.setType(Tk_ERR);
    ErrorMsg err("mismatched literal", startLine, startColumn);
    setErrorMessage(err);
    recover();
  } else {
    tk.setType(Tk_Const);
    tk.setName(str);
    advance(); // skip '\''
  }

}

void Lexer::recover() {
  const auto sz = input.size();

  while (pos < sz && !isspace(input[pos])) {
    advance();
  }
}

void Lexer::advance() {
  auto ch = input[pos];
  if (ch == '\n') {
    line++;
    column = 0;
  } else {
    ++column;
  }
  ++pos;
}

int main() {

  freopen("input", "r", stdin);

  ostringstream oss;
  oss << cin.rdbuf();

  string input = oss.str();
  Lexer lexer(input);

  bool cont;

  do {
    Token tk = lexer.nextToken();

    switch (tk.getType()) {
      case Tk_ID:
        cout << "id: " << tk.getName() << endl;
        break;
      case Tk_ASSIGN:
        cout << "ASSIGN" << endl;
        break;
      case Tk_SEMI:
        cout << "SEMI" << endl;
        break;
      case Tk_Const:
        cout << "const: " << tk.getName() << endl;
        break;
      case Tk_EOF:
        cout << "EOF" << endl;
        break;
      case Tk_ERR:
        cout << lexer.getErrorMessage().toString() << endl;
        break;

    }
    cont = tk.getType() != Tk_EOF;

  } while (cont);

  return 0;
}
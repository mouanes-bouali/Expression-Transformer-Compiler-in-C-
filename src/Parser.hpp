/**
  @author Mouanes Bouali, VUT FIT Brno, xboualm00


the context free grammar:
program  → begin function_call+ end
function_call     → FUNC "(" expr ("," expr) ")"
expr     → NUMBER | function_call      // arguments: number OR function_call
Number: number

the grammar accepts many trees or functions like add() add( )....

the format:
begin
functions
end
Node* leftChild,Node* rightChild,Node*,Node*middleCHild
*/
#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "Scanner.hpp"
// the data structure for the syntax tree 
struct Node {
  Node* leftChild;
  Node* rightChild;
  Node* middleChild;
  TokenType_ nodeType;
  std::string nodeValue;
  Node() : leftChild(nullptr), rightChild(nullptr), middleChild(nullptr) {}
  ~Node() = default;
};




class Parser {
 private:
  // vector(token)
 std::vector<Node*> _mainNodes;
  Scanner _scanner;



    // ─ ─ ─ ─ Token Type checkers  ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
  bool isFunction(TokenType_ token) {
    return token == ADD || token == SUB || token == MUL || token == DIV ||
           token == MOD || token == POW || token == TERN;
  }
  bool isParenthese(TokenType_ token) {
    return token == LEFT_PAREN || token == RIGHT_PAREN;
  }
  bool isNumber(TokenType_ token) { return token == NUMBER; }
  bool isComma(TokenType_ token) { return token == COMMA; }
  Node* initNode(TokenType_ tokentype, std::string value) {
    Node* node = new Node();
    node->nodeValue = value;
    node->nodeType = tokentype;

    return node;
  }
  bool isRightAssociative(TokenType_ type){
      return type==POW || type==TERN;
  }
  int functionPriority(TokenType_ type){
    switch (type) {
        
        case TERN: return 1;
        case ADD : return 2;
        case SUB: return 2;
        case DIV :return 3;
        case MUL :return 3;
        case MOD : return 3;
        case POW: return 4;
        default: return 5;
    }
  } 


  // ─ ─ ─ ─ Token Type Transformer to stirng  ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
   
  std::string transformFunctionTypeToExpression(TokenType_ type){
    switch (type) {
    case ADD: return "+";
    case SUB: return "-";
    case MUL: return "*";
    case DIV: return "/";
    case POW: return "^";
    case MOD: return "%";
    
    }
    return "";
  }


   // ─ ─ ─ ─ Syntax tree builders  ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
   
   // the method is responsible of traversing the tree to the leafs.
  // it checks if the token is a leaf number to initialize it, or a if the token is 
  // a function so it calls function call to create a new sub tree for the funciton
  //it returns a pointer of this new tree or root of the function to the father (caller)
   Node* expression(Token token) {
    if (isNumber(token.getType())) {
        return initNode(NUMBER, token.getLexime());
    }
    if (isFunction(token.getType())) {
        return functionCall(token);
    }
    // error
    return nullptr;
} 
  // the method creates a tree that represents a function format
  // father node is the function type, and left/middle/right children are the expression of the function
  // it follows this format: Func(expression, expression)
  Node* functionCall(Token token) {
    auto fatherNode = initNode(token.getType(), token.getLexime());
    token = _scanner.ReadToken();

    if (!isParenthese(token.getType())) {
      // print ( missing
      return nullptr;;
    }
     // getting the first left child to left part of the function
    token = _scanner.ReadToken();
    fatherNode->leftChild = expression(token);

    // check if there is a ","
    token = _scanner.ReadToken();
    if (!isComma(token.getType())) {
      // print error
    }

    // getting the first middle child to middle part of the function
    token = _scanner.ReadToken();
    fatherNode->middleChild = expression(token);

    // if the function is a Tern so it has the third child (the right one)
        if (fatherNode->nodeType == TERN) {
          token = _scanner.ReadToken();
            if (!isComma(token.getType())) {
              // print error
                  }
                  
              token = _scanner.ReadToken();
              fatherNode->rightChild = expression(token);
              }  


     token = _scanner.ReadToken();
    if (!isParenthese(token.getType())) {
      // print ( missing
      return nullptr;
    }
    return fatherNode;
  
  }



   // ─ ─ ─ ─ Sementique part that reads the generated syntax tree  ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
    // the method is the one which reads the generated syntax tree in the desired way
    //the for is to go through all the trees 
    void printExpression(){
    for (Node* tree : _mainNodes) {
      // traverses the tree saving the it's content in a string
      std::string fullExpression=  readNodeValue(tree,false);

      std::cout<<fullExpression+" / ";
    }
  }
  // the method that traverses on tree given the root pointer
 std::string readNodeValue(Node* node, bool inParentheses) {
    std::string expression = "";
    // right associative have a defrent logic than left ones
    bool isRassosiative = isRightAssociative(node->nodeType);
    // if a number stop the recursive reading and return the number value
    if (isNumber(node->nodeType)) {
        return node->nodeValue;
    }

    bool addLeftChildParentheses = false;
    bool addMiddleChildParentheses = false;
    bool addRightChildParentheses = false;
    
    
     // left child reading logic
    if (functionPriority(node->nodeType) > functionPriority(node->leftChild->nodeType)) {
        addLeftChildParentheses = true;
    } else if (functionPriority(node->nodeType) == functionPriority(node->leftChild->nodeType)) {
        addLeftChildParentheses = isRassosiative;
    }
    // middle child reading logic
    if (functionPriority(node->nodeType) > functionPriority(node->middleChild->nodeType)) {
        addMiddleChildParentheses = true;
    } else if (functionPriority(node->nodeType) == functionPriority(node->middleChild->nodeType)) {
        addMiddleChildParentheses = !isRassosiative;
    }
    
    // right child only exists for TERN
    if (node->nodeType == TERN && node->rightChild) {
        if (functionPriority(node->nodeType) > functionPriority(node->rightChild->nodeType)) {
            addRightChildParentheses = true;
        } else if (functionPriority(node->nodeType) == functionPriority(node->rightChild->nodeType)) {
            addRightChildParentheses = !isRassosiative;
        }
    }
      // checking if the children are numbers so no priority to compare
    if (functionPriority(node->leftChild->nodeType)==0) {
      addLeftChildParentheses=false;
    }
     if (functionPriority(node->middleChild->nodeType)==0) {
      addMiddleChildParentheses=false;
    }
    std::string left = readNodeValue(node->leftChild, addLeftChildParentheses);
    std::string mid  = readNodeValue(node->middleChild, addMiddleChildParentheses);
      

    // tern case
    if (node->nodeType == TERN) {
        std::string right = readNodeValue(node->rightChild, addRightChildParentheses);
        expression = left + "?" + mid + ":" + right;
    } else {
        std::string op = transformFunctionTypeToExpression(node->nodeType);
        if (node->nodeType == POW) {
          expression = left + op + mid;
        } else {
          expression = left + " " + op + " " + mid;
        }
    }

    if (inParentheses) {
        expression = "(" + expression + ")";
    }

    return expression;
}   





 // ─ ─ ─ ─ Public   ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
 public:
 Parser(Scanner scanner) : _scanner(scanner) {}
 
 void startParsing() {
    auto token = _scanner.ReadToken();
    if (token.getType() == TokenType_::BEGIN) {
    }
    // while first of call()
    token = _scanner.ReadToken();
    while (isFunction(token.getType())) {
      _mainNodes.push_back(functionCall(token));
      token = _scanner.ReadToken();
    }
    if (token.getType() == TokenType_::END) {
    }
  }

   std::string getExpression() {
      std::string result = "";
      bool first = true;
      for (Node* tree : _mainNodes) {
          if (!first) {
              result += '\n';
          }
          result += readNodeValue(tree, false);
          first = false;
      }
      return result;
  }
};

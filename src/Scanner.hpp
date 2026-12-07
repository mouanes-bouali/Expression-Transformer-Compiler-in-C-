/**
 *
 * @author      Mouanes Bouali, VUT FIT Brno, xboualm00
 * @brief       The file includes the implementation of the scanner. It applys the FA in a way of 
              each state is represented as a function which checks the input and redirects to its following
              state.
              When the function returns, the function caller (scanToken) checks if the returned string is in final state,
              if it is than it is a token, else undifiened
              
              Code Structure:
           Private:   
              Variables
              Character predicates
              Skipping helpers
              Scanners // which are the states, Scantoken() is the responsible of calling the function and adding the tokens if
                            they are valid
          Public:
              Object creattion
              Getters
              Readtoken // used by the parser to get token by token

            

            state               code representaion 

            start fA             scanTokens()
            q3                   scanNumberAfterSign()
            q5                   scanNumberAfterDot()
            q8                   scanNumberAfterExponent()
             the rest of states are checked directly by an if
*/

#include "ErrorHandler.hpp"
#include "Token.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class Scanner {
private:
// ─ ─ ─ ─ Variables  ─────────────────────────────────────────────────────────────────────────────────── ─ ── ─ ─ ─ ─ ─ ─ ─ 
   ErrorHandler _errorHandler;
  std::string _codeText;
  std::vector<Token> _tokens;

  // indexes for the start of scaning a token and the last charcter (current) returned from scannin
    // to keep a track of the strings
  int _currentCharacterIndex = 0;
  int _startLeximeIndex = -1;
 // the bool that used of the scanner function to flag if a string reading ended in a final state or no
  bool inFinalState = false;

  // a map that saves the function and its token representation
  const std::unordered_map<std::string, TokenType_> _keyWordsMap = {
      {"add", TokenType_::ADD}, {"sub", TokenType_::SUB},
      {"pow", TokenType_::POW}, {"mul", TokenType_::MUL},
      {"div", TokenType_::DIV}, {"tern", TokenType_::TERN},
    {"begin", TokenType_::BEGIN}, {"end", TokenType_::END},
  {"mod", TokenType_::MOD}};
      








 // ─ ─ ─ Character Predicates ───────────────────────────────── ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ 
    // Readable helpers for comparing and checking characters type
  bool atTheTextEnd() { return _currentCharacterIndex >= _codeText.length(); }
  bool isLowerCaseAlphabet(char character) {
    return character >= 'a' && character <= 'z';
  }
  bool isKeyWord(std::string lexime) {
    auto stringFound = _keyWordsMap.find(lexime);
    return stringFound != _keyWordsMap.end();
  }
  bool isSign(char charcter) { return charcter == '-' || charcter == '+'; }
  bool isNumber(char character) { return character >= '0' && character <= '9'; }
  bool isDot(char character) { return character == '.'; }
  bool isExponent(char character) { return character == 'e'; }




// ─ ─ ─ Methods helper ───────────────────────────────── ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ 
  /**
 * @brief Sets the the code text into the scanner (called in object creation)
 * 
 */
  void setCodeText(std::string text) { _codeText = text; }
  void addToken(TokenType_ type, std::string lexime) {
    Token token = Token(type, lexime);
    _tokens.push_back(token);
    
  }
  /**
 * @brief extracts a string given to indexes of a string
 
 */
  std::string extractStringFromText(int startString, int endString,
                                    std::string text) {
    return text.substr(startString, endString - startString);
  }
/**
 * @brief advences to the next charcter in the source code
 */
  char advance() { return getCurrentCharacterInText(_currentCharacterIndex++); }

  // checks what's the next character
  char peekNextCharacter() { return _codeText[_currentCharacterIndex + 1]; }






// ─ ─ ─ Skiping Helpers  ───────────────────────────────── ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ 
  // skips comments in forma /* comment */  character, so it advences the character until it goes after the comment
void skipComment() {
    while (getCurrentCharacterInText(_currentCharacterIndex) != '*' &&
           peekNextCharacter() != '/') {

      _currentCharacterIndex++;
    }
    _currentCharacterIndex += 2;
  }
  //skips any " "
  void skipSpace() {
    while (getCurrentCharacterInText(_currentCharacterIndex) == ' ') {
      _currentCharacterIndex++;
    }
  }




    // ─── Scanners ────────────────────────────────────────────────────────────────────────────────────────────────────────────
  // the state that scans a seqenece of alphabetical characters
  void scanString() {
    char alphabet = advance();
    while (isLowerCaseAlphabet(alphabet)) {

      alphabet = advance();
    }

    _currentCharacterIndex--;
  }
 

  void scanNumberAfterSign() {

    char number = advance();
    if (isNumber(number)) {
      inFinalState = true;
    }
    while (isNumber(number)) {

      number = advance();
    }
    char character = number;
    if (isDot(character)) {
      inFinalState = false;
      scanNumberAfterDot();
    } else if (isExponent(character)) {
      scanNumberAfterExponent();
    } else {
      _currentCharacterIndex--;
    }
  }


  void scanNumberAfterDot() {
    char number = advance();
    if (isNumber(number)) {
      inFinalState = true;
    }else {
     inFinalState = false;
     return;
    }
    while (isNumber(number)) {
      number = advance();
    }

    char character = number;
    if (isExponent(character)) {
      inFinalState = true;
      scanNumberAfterExponent();
    } else {
      _currentCharacterIndex--;
    }
  }


  void scanNumberAfterExponent() {
    inFinalState = false;
    char character = advance();
    if (isSign(character)) {
      character = advance();
    }
    if (isNumber(character)) {
      inFinalState = true;
    }
    while (isNumber(character)) {
      character = advance();
    }
    _currentCharacterIndex--;
  }

  // the function that is responsible of scaning and saving the tokens
  void scanToken() {
    char character = advance();
    // if current character is a space  then consumeSpaces
    switch (character) {
    case ' ':
      skipSpace();
      break;
    case '\t':
    case '\n':
    case '\r':
      break;
    case '/': if (getCurrentCharacterInText(_currentCharacterIndex) == '*')
              {
                _currentCharacterIndex += 2; // skiping the first "/*"
                skipComment();
               }
      break ;

    case '(': addToken(TokenType_::LEFT_PAREN, "(");
      break;
    case ')': addToken(TokenType_::RIGHT_PAREN, ")");
      break;
      case ',': addToken(TokenType_::COMMA, ",");
      break;

    default:
      if (isNumber(character)) {
        inFinalState = true;
        scanNumberAfterSign();
        if (inFinalState == false) {
          // throw expection No number after DOt non defined;
          _errorHandler.printNumberFormatWrong();
          _errorHandler.isTherAnLexicalError();
        } else {
          addToken(NUMBER,
                   extractStringFromText(_startLeximeIndex,
                                         _currentCharacterIndex, _codeText));
        }
        //else if next charc is not a number but a sign
      } else if (isSign(character)) {
        inFinalState = false;
        skipSpace();
        scanNumberAfterSign();
               if (inFinalState == false) {
                    // if scaning the number returns a non final state, means the number format is wrong
                   _errorHandler.printNumberFormatWrong();
                   _errorHandler.isTherAnLexicalError();
               } else {
                 addToken(NUMBER,
                          extractStringFromText(_startLeximeIndex,
                                                _currentCharacterIndex, _codeText));
        }
        

       // else if it is not a number or a sign and is an alphabet char                                
      } else if (isLowerCaseAlphabet(character)) {

           scanString();
            std::string lexime = extractStringFromText(
            _startLeximeIndex, _currentCharacterIndex, _codeText);
              // check if the returned string is part of our syntax
          if (isKeyWord(lexime)) {
          auto keyWord = _keyWordsMap.find(lexime);
          addToken(keyWord->second, lexime);
                
              } else {
                // throw expection string not defined
                _errorHandler.LexicalerrorHappened();
                _errorHandler.printStringNotDefined(lexime);
                    }
      } else {
        // throw expection charcter not defined
        _errorHandler.printCharacterUndefined(character);
        _errorHandler.LexicalerrorHappened();
      }
    }
  }
 // ─── Public  ────────────────────────────────────────────────────────────────────────────────────────────────────────────
public:
  Scanner(std::string CodeText, ErrorHandler errorHundler)

  {
    _errorHandler = errorHundler;
    _codeText = CodeText;
  };
  
  ~Scanner(){

  };
   // ─── Getters ────────────────────────────────────────────────────────────────────────────────────────────────────────────
  char getCurrentCharacterInText(int CurrentCharacter) {
    return _codeText[CurrentCharacter];
  }

  std::vector<Token> getTokens() { return _tokens; }








 // ─── Scan ────────────────────────────────────────────────────────────────────────────────────────────────────────────
  void scanTokens() {
    _currentCharacterIndex = 0;
    while (!atTheTextEnd()) {
      _startLeximeIndex = _currentCharacterIndex;
      scanToken();
    }
  }
   Token ReadToken() {
     while (!atTheTextEnd()) {
       _startLeximeIndex = _currentCharacterIndex;
       const std::size_t tokenCount = _tokens.size();
      scanToken();
       if (_tokens.size() > tokenCount) {
         return _tokens.back();
       }
     }
     return Token(TokenType_::END, "");
  }
};
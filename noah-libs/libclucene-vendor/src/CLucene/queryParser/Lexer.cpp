/*------------------------------------------------------------------------------
* Copyright (C) 2003-2006 Ben van Klinken and the CLucene Team
* 
* Distributable under the terms of either the Apache License (Version 2.0) or 
* the GNU Lesser General Public License, as specified in the COPYING file.
------------------------------------------------------------------------------*/
#include "CLucene/StdHeader.h"
#include "Lexer.h"

#include "CLucene/util/FastCharStream.h"
#include "CLucene/util/Reader.h"
#include "CLucene/util/StringBuffer.h"
#include "TokenList.h"
#include "QueryToken.h"
#include "QueryParserBase.h"

CL_NS_USE(util)

CL_NS_DEF(queryParser)
  #define SPACE         (_istspace((TCHAR)ch) != 0)
  #define ALPHA         (_istalpha((TCHAR)ch) != 0)
  #define DIGIT         (_istdigit(ch) != 0)
  #define _CJK			(  (ch>=0x3040 && ch<=0x318f) || \
  						   (ch>=0x3300 && ch<=0x337f) || \
  						   (ch>=0x3400 && ch<=0x3d2d) || \
  						   (ch>=0x4e00 && ch<=0x9fff) || \
  						   (ch>=0xf900 && ch<=0xfaff) || \
  						   (ch>=0xac00 && ch<=0xd7af) ) //korean

Lexer::Lexer(QueryParserBase* queryparser, const TCHAR* query) {
   //Func - Constructor
   //Pre  - query != NULL and contains the query string
   //Post - An instance of Lexer has been created

	this->queryparser = queryparser;

   CND_PRECONDITION(query != NULL, "query is NULL");

   //The InputStream of Reader must be destroyed in the destructor
   delSR = true;

   StringReader *r = _CLNEW StringReader(query);

   //Check to see if r has been created properly
   CND_CONDITION(r != NULL, "Could not allocate memory for StringReader r");

   //Instantie a FastCharStream instance using r and assign it to reader
   reader = _CLNEW FastCharStream(r);

   //Check to see if reader has been created properly
   CND_CONDITION(reader != NULL, "Could not allocate memory for FastCharStream reader");

   //The InputStream of Reader must be destroyed in the destructor
   delSR = true;

}


Lexer::Lexer(QueryParserBase* queryparser, Reader* source) {
   //Func - Constructor
   //       Initializes a new instance of the Lexer class with the specified
   //       TextReader to lex.
   //Pre  - Source contains a valid reference to a Reader
   //Post - An instance of Lexer has been created using source as the reader

	this->queryparser = queryparser;

   //Instantie a FastCharStream instance using r and assign it to reader
   reader = _CLNEW FastCharStream(source);

   //Check to see if reader has been created properly
   CND_CONDITION(reader != NULL, "Could not allocate memory for FastCharStream reader");

   //The InputStream of Reader must not be destroyed in the destructor
   delSR  = false;
}


Lexer::~Lexer() {
   //Func - Destructor
   //Pre  - true
   //Post - if delSR was true the InputStream input of reader has been deleted
   //       The instance of Lexer has been destroyed

   if (delSR) {
      _CLDELETE(reader->input);
   }

   _CLDELETE(reader);
}


void Lexer::Lex(TokenList *tokenList) {
   //Func - Breaks the input stream onto the tokens list tokens
   //Pre  - tokens != NULL and contains a TokenList in which the tokens can be stored
   //Post - The tokens have been added to the TokenList tokens

   CND_PRECONDITION(tokenList != NULL, "tokens is NULL");

   //Get all the tokens
   while(true) {
      //Add the token to the tokens list
	  
	  //Get the next token
	  QueryToken* token = _CLNEW QueryToken;
	  if ( !GetNextToken(token) ){
		_CLDELETE(token);
		break;
	  }
      tokenList->add(token);
   }

   //The end has been reached so create an EOF_ token
   //Add the final token to the TokenList _tokens
   tokenList->add(_CLNEW QueryToken( QueryToken::EOF_));
}


// vendor: a query is words, numbers and runs of CJK characters, with * and ?. All other characters
// are skipped: no AND/OR/NOT, + - ! ( ) : ^ ~, no "phrases", no [ranges] and no \\ escapes.
bool Lexer::GetNextToken(QueryToken* token) {
   while(!reader->Eos()) {
      int ch = reader->GetNext();
	  if ( ch == -1 )
		break;

      // skipping whitespaces
      if( SPACE ) {
         continue;
      }
      if( _CJK ) {
         if( ReadTerm_CJK(ch, token) )
            return true;
      }else if( ALPHA ) {
         if( ReadTerm_Alpha(ch, token) )
            return true;
      }else if( DIGIT ) {
         if( ReadTerm_Number(ch, token) )
            return true;
      }else if( ch == '*' || ch == '?' ) {
         if( ReadTerm_Star(ch, token) )
            return true;
      }
   }
   return false;
}

bool Lexer::ReadTerm_Alpha(const TCHAR prev, QueryToken* token) {
   int ch = prev;
   if( ch == 0 || ch == -1 )
      return false;

   int32_t asteriskCount = 0;
   bool hasQuestion = false;
   StringBuffer val;

   while( ch != 0 && ch != -1 ) {
      if( SPACE )
         break;
      if( _CJK || DIGIT ) {
         reader->UnGet();
         break;
      }
      if( ch == '?' )
         hasQuestion = true;
      else if( ch == '*' )
         asteriskCount++;
      else if( !ALPHA )
         break;
      val.appendChar(ch);
      ch = reader->GetNext();
   }

   if(hasQuestion)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else if(asteriskCount == 1 && val.getBuffer()[val.length() - 1] == '*')
      token->set(val.getBuffer(), QueryToken::PREFIXTERM);
   else if(asteriskCount > 0)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else
      token->set(val.getBuffer(), QueryToken::TERM);
   return true;
}

bool Lexer::ReadTerm_Number(const TCHAR prev, QueryToken* token) {
   int ch = prev;
   if( ch == 0 || ch == -1 )
      return false;

   int32_t asteriskCount = 0;
   bool hasQuestion = false;
   StringBuffer val;

   while( ch != 0 && ch != -1 ) {
      if( SPACE )
         break;
      if( _CJK || ALPHA )
         goto unget;
      if( ch == '?' )
         hasQuestion = true;
      else if( ch == '*' )
         asteriskCount++;
      else if( !DIGIT ) {
         if( ch != '.' )
            break;
         ch = reader->GetNext();
         if( !DIGIT )
            goto unget;
         val.appendChar('.');
      }
      val.appendChar(ch);
      ch = reader->GetNext();
   }
   goto end;
unget:
   reader->UnGet();
end:
   if(hasQuestion)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else if(asteriskCount == 1 && val.getBuffer()[val.length() - 1] == '*')
      token->set(val.getBuffer(), QueryToken::PREFIXTERM);
   else if(asteriskCount > 0)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else
      token->set(val.getBuffer(), QueryToken::NUMBER);
   return true;
}

bool Lexer::ReadTerm_Star(const TCHAR prev, QueryToken* token) {
   int ch = prev;
   if( ch == 0 || ch == -1 )
      return false;

   int32_t asteriskCount = 0;
   bool hasQuestion = false;
   int kind = 0;        // 2: a number, 3: a word
   StringBuffer val;

   while( true ) {
      if( ch == 0 || ch == -1 )
         break;
      if( SPACE )
         break;
      if( ch == '?' )
         hasQuestion = true;
      else if( ch == '*' )
         asteriskCount++;
      else if( _CJK )
         goto unget;
      else if( DIGIT ) {
         if( kind == 0 )
            kind = 2;
         else if( kind != 2 )
            goto unget;
      }else if( ALPHA ) {
         if( kind == 0 )
            kind = 3;
         else if( kind != 3 )
            goto unget;
      }else if( ch == '.' && (kind == 0 || kind == 2) ) {
         ch = reader->GetNext();
         if( !DIGIT )
            goto unget;
         val.appendChar('.');
         kind = 2;
      }else
         break;
      val.appendChar(ch);
      ch = reader->GetNext();
   }
   goto end;
unget:
   reader->UnGet();
end:
   if( kind == 0 )       // only * and ?
      return false;
   if(hasQuestion)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else if(asteriskCount == 1 && val.getBuffer()[val.length() - 1] == '*')
      token->set(val.getBuffer(), QueryToken::PREFIXTERM);
   else if(asteriskCount > 0)
      token->set(val.getBuffer(), QueryToken::WILDTERM);
   else
      token->set(val.getBuffer(), QueryToken::TERM);
   return true;
}

bool Lexer::ReadTerm_CJK(const TCHAR prev, QueryToken* token) {
   int ch = prev;
   if( ch == 0 || ch == -1 )
      return false;

   StringBuffer val;
   while( _CJK ) {
      val.appendChar(ch);
      ch = reader->GetNext();
   }
   reader->UnGet();
   token->set(val.getBuffer(), QueryToken::TERM);
   return true;
}

CL_NS_END

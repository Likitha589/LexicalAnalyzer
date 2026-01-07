/*DOCUMENTATION
Name : Pasam Likitha
Description : Lexical Analyzer project
Date : 09-09-25
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define RED     "\033[1;31m"
#define WHITE   "\033[0;37m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[0;36m"
#define YELLOW  "\033[1;33m"
#define MAGENTA "\033[0;35m"
#define RESET   "\033[0m"

const char *keywords[] = 
{
  "int", "char", "float", "double", "if", "else", "while", "for",
  "do", "switch", "case", "break", "continue", "return", "void",
  "long", "short", "signed", "unsigned", "const", "static", "struct",
  "typedef", "union", "enum", "goto", "sizeof", "volatile", "default",
  "extern", "register", "auto"
};

int keywordCount = sizeof (keywords) / sizeof (keywords[0]);

int isKeyword (const char *word)//keyword validation based on the above array of strings
{
  int i;
  for (i = 0; i < keywordCount; i++)
    {
      if (strcmp (word, keywords[i]) == 0)
	return 1;
    }
  return 0;
}

int isIdentifier (const char *word)//variable validation
{
  if (!(isalpha (word[0]) || word[0] == '_'))
    return 0;
  for (int i = 1; word[i]; i++)
    {
      if (!(isalnum (word[i]) || word[i] == '_'))
	return 0;
    }
  return 1;
}

int isNumber (const char *word)//number/digit validation
{
  int i;
  for (i = 0; word[i]; i++)
    {
      if (!isdigit (word[i]))
	return 0;
    }
  return 1;
}

int isOperatorChar (const char *str)//operator validation-including relational operators
{
  if (strncmp (str, "++", 2) == 0)
    return 2;
  if (strncmp (str, "--", 2) == 0)
    return 2;
  if (strncmp (str, "==", 2) == 0)
    return 2;
  if (strncmp (str, "!=", 2) == 0)
    return 2;
  if (strncmp (str, "<=", 2) == 0)
    return 2;
  if (strncmp (str, ">=", 2) == 0)
    return 2;
  if (strncmp (str, "&&", 2) == 0)
    return 2;
  if (strncmp (str, "||", 2) == 0)
    return 2;

  if (strchr ("+-*/%=<>!&|^", str[0]))
    return 1;

  return 0;
}

int isSymbolChar (char c)//symbol validation
{
  return strchr ("(){};,[]", c) != NULL;
}

int isValidHex (const char *word)//hexadecimal validation
{
  if (!(word[0] == '0' && (word[1] == 'x' || word[1] == 'X')))
    return 0;
  if (strlen (word) < 2)
    return 0;
  for (int i = 2; word[i]; i++)
    {
      if (!
	  ((word[i] >= '0' && word[i] <= '9')
	   || (word[i] >= 'A' && word[i] <= 'F') || (word[i] >= 'a'
						     && word[i] <= 'f')))
	return 0;
    }
  return 1;
}

int isValidBinary (const char *word)//binary validation
{
  if (!(word[0] == '0' && (word[1] == 'b' || word[1] == 'B')))
    return 0;
  if (strlen (word) < 2)
    return 0;

  for (int i = 2; word[i]; i++)
    {
      if (word[i] != '0' && word[i] != '1')
	return 0;
    }
  return 1;
}

int isValidOctal (const char *word)//octal validation
{
  if (word[0] != '0')
    return 0;
  if (strlen (word) == 1)
    return 0;
  for (int i = 1; word[i]; i++)
    {
      if (word[i] < '0' || word[i] > '7')
	return 0;
    }
  return 1;
}

int isValidFloat (const char *word)//float validation
{
  int i = 0, dot = 0, exp = 0, digit = 0;
  if (!isdigit (word[0]) && word[0] != '.')
    return 0;
  while (word[i])
    {
      char c = word[i];
      if (isdigit (c))
	{
	  digit = 1;
	  i++;
	}
      else if (c == '.')
	{
	  if (dot > 0 || exp > 0)
	    return 0;
	  dot++;
	  i++;
	}
      else if (c == 'e' || c == 'E')
	{
	  if (exp > 0 || !digit)
	    return 0;
	  exp++;
	  i++;
	  if (word[i] == '+' || word[i] == '-')
	    i++;
	  if (!isdigit (word[i]))
	    return 0;
	}
      else if ((c == 'f' || c == 'F' || c == 'l' || c == 'L')
	       && word[i + 1] == '\0')
	{
	  return 1;
	}
      else
	{
	  return 0;
	}
    }
  return (dot > 0 || exp > 0);
}


int main (int argc,char *argv[])
{
  FILE *fp;
  int linenum = 0;
  int roundTop = 0, curlyTop = 0, squareTop = 0;
  int roundPos[1000], curlyPos[1000], squarePos[1000];

  if(argc<2)
  {
	  printf(RED"PLEASE ENTER THE FILE NAME IN COMMAND LINE ARGUMENT-> Eg:(./a.out <file_name>)\n");
	  return 1;
  }

  fp = fopen (argv[1], "r");
  if (fp == NULL)
    {
      perror ("ERROR: ");
      return 1;
    }
  printf(RED"------------------------------------------\n");
  printf(WHITE "THE LEXICAL ANALYSIS OF %s is:\n",argv[1]);
  printf(RED"------------------------------------------\n");
  char line[1000];
  int c = 0;
  int flag=0;
  while (fgets(line, sizeof(line), fp))
  {
	  linenum++;
	  if(strncmp(line,"#if 0",5)==0)//skips preprocessor directive #if 0
	  {
		  flag=1;
		  continue;
	  }
          if(strncmp(line,"#if 1",5)==0)//analyzes #if 1
	  {
		  flag=0;
		  continue;
	  }
	  if(strncmp(line,"#endif",6)==0)//till #endif
          {
                  flag=0;
                  continue;
          }

	  if(line[0]=='#')//checks for other preprocessor directives(inbuilt/user defined)
		  continue;
	  if(flag==1)
		  continue;

        for (int i = 0; line[i] != '\0';)
        {
        if (c == 1)  // inside multi-line comment
        {
            if (line[i] == '*' && line[i + 1] == '/')
            {
                c = 0;       // end of multi-line comment
                i += 2;
            }
            else
            {
                i++;
            }
            continue;
        }
	  // detect comment start
	  if (line[i] == '/' && line[i + 1] == '/')//single line comment
	    break;		
	  if (line[i] == '/' && line[i + 1] == '*')//multi line comment
	    {
	      c = 1;
	      i += 2;
	      continue;
	    }

	  // skip spaces
	  if (isspace (line[i]))
	    {
	      i++;
	      continue;
	    }

	  // handle symbols & parentheses
	  if (isSymbolChar (line[i]))
	    {
	      printf (GREEN "SYMBOL : %-25c\n\n" RESET, line[i]);

	      if (line[i] == '(')
		{
		  roundPos[roundTop++] = linenum;
		}
	      else if (line[i] == ')')
		{
		  if (roundTop > 0)
		    {
		      roundTop--;	// matched
		    }
		  else
		    {
		      printf (RED
			      "COMPILER ERROR: unmatched closing ')' at line %d\n\n"
			      RESET, linenum);
		      return 0;
		    }
		}
	      else if (line[i] == '{')
		{
		  curlyPos[curlyTop++] = linenum;
		}
	      else if (line[i] == '}')
		{
		  if (curlyTop > 0)
		    {
		      curlyTop--;
		    }
		  else
		    {
		      printf (RED
			      "COMPILER ERROR: unmatched closing '}' at line %d\n\n"
			      RESET, linenum);
		      return 0;
		    }
		}
	      else if (line[i] == '[')
		{
		  squarePos[squareTop++] = linenum;
		}
	      else if (line[i] == ']')
		{
		  if (squareTop > 0)
		    {
		      squareTop--;
		    }
		  else
		    {
		      printf (RED
			      "COMPILER ERROR: unmatched closing ']' at line %d\n\n"
			      RESET, linenum);
		      return 0;
		    }
		}

	      i++;
	      continue;
	    }

	  // handle operators
	  int oplen = isOperatorChar (&line[i]);
	  if (oplen > 0)
	    {
	      char op[3] = { 0 };
	      strncpy (op, &line[i], oplen);
	      op[oplen] = '\0';
	      printf (MAGENTA "OPERATOR : %-25s\n\n" RESET, op);
	      i += oplen;
	      continue;
	    }

	  // handle string literals
	  if (line[i] == '"')
	    {

	      char str[1000] = "";
	      int j = 0;
	      int startline = linenum;
	      str[j++] = line[i++];
	      while (line[i] && line[i] != '"')
		str[j++] = line[i++];
	      if (line[i] == '"')
		{
		  str[j++] = line[i++];
		  str[j] = '\0';
		  printf (YELLOW "STRING LITERAL : %-25s\n\n" RESET, str);
		}
	      else
		{
		  printf (RED
			  "COMPILER ERROR: unclosed string literal starting at line %d\n\n"
			  RESET, startline);
		  return 0;
		}
	      continue;
	    }
	  //Character constants
	  if (line[i] == '\'')
	    {
	      char str[1000] = "";
	      int j = 0;
	      int startLine = linenum;
	      str[j++] = line[i++];
	      while (line[i] && line[i] != '\'')
		str[j++] = line[i++];
	      if (line[i] == '\'')
		{
		  str[j++] = line[i++];
		  str[j] = '\0';
		  int len=j;
		  if(len==3)
		  {
		  printf (WHITE "CHARACTER : %-25s\n\n" RESET, str);
		  }
		  else if(len==4 && str[1]=='\\')
		  {
			  printf(WHITE "CHARACTER : %-25s\n\n" RESET,str);
		  }
		  else
		  {
			   printf(RED
                                  "COMPILER ERROR at line %d: invalid char constant %-25s\n\n"
                                  RESET, startLine, str);
            return 0;
		  }
		}
	      else
		{
		  printf (RED
			  "COMPILER ERROR: unclosed character literal starting at line %d\n\n"
			  RESET, startLine);
		  return 0;
		}
	      continue;
	    }

	  // collect a word/number
	  char word[100];
	  int j = 0;
	  while (line[i] && !isspace (line[i]) && !isSymbolChar (line[i])
		 && !isOperatorChar (&line[i]))
	    {
	      word[j++] = line[i++];
	    }
	  word[j] = '\0';

	  if (strlen (word) == 0)
	    {
	      i++;
	      continue;
	    }

	  // classify word
	  if (isKeyword (word))
	    {
	      printf (CYAN "KEYWORD : %-25s\n\n" RESET, word);
	    }
	  else if (isdigit (word[0])|| (word[0]=='.' && isdigit(word[1])))
	    {
	      int len = strlen (word);

		if (word[0] == '0' && (word[1] == 'x' || word[1] == 'X'))
		{
		  if (isValidHex (word))
		    printf (WHITE "HEXADECIMAL : %-25s\n\n" RESET, word);
		  else
		    {
		      printf (RED
			      "COMPILER ERROR at line %d: invalid hexadecimal constant %-25s\n\n"
			      RESET, linenum, word);
		      return 0;
		    }
		}
	      else if (word[0] == '0' && (word[1] == 'b' || word[1] == 'B'))
		{
		  if (isValidBinary (word))
		    printf (WHITE "BINARY : %-25s\n\n" RESET, word);
		  else
		    {
		      printf (RED
			      "COMPILER ERROR at line %d: invalid binary constant %-25s\n\n"
			      RESET, linenum, word);
		      return 0;
		    }
		}
	      else if (word[0] == '0' && len > 1 && isdigit(word[1]) && !strchr(word,'.') && !strchr(word,'e') && !strchr(word,'E'))
		{
		  if (isValidOctal (word))
		    printf (WHITE "OCTAL : %-25s\n\n" RESET, word);
		  else
		    {
		      printf (RED
			      "COMPILER ERROR at line %d: invalid octal constant %-25s\n\n"
			      RESET, linenum, word);
		      return 0;
		    }
		}
	     else if (strchr (word, '.') || strchr (word, 'e')
		       || strchr (word, 'E') || word[len - 1] == 'f'
		       || word[len - 1] == 'F' || word[len-1]=='l' || word[len-1]=='L')
		{
			 int hasDot = 0, hasExp = 0, valid = 1;

                         for (int k = 0; k < len; k++) 
			 {
                                    char c = word[k];
                                    if (c == '.') 
				    {
                                        if (hasDot) 
					{
					       	valid = 0; 
						break;
				       	}
                                    hasDot = 1;
                                    }
                                    else if (c == 'e' || c == 'E') 
				    {
                                        if (hasExp) 
					{ 
						valid = 0; 
						break;
				       	}
                                    hasExp = 1;
                                    // allow + or - after e/E
                                    if (word[k+1] == '+' || word[k+1] == '-') k++;
                                    if (!isdigit(word[k+1])) { valid = 0; break; }
                                    }
                                    else if (!isdigit(c) && c != 'f' && c != 'F' && c != 'l' && c != 'L')
				    {
                                          valid = 0;
                                          break;
                                    } 
                          }

                          if (valid && (hasDot || hasExp)) {
                                    printf(WHITE "FLOAT CONSTANT : %-25s\n\n" RESET, word);
                         } else {
                                    printf(RED "COMPILER ERROR at line %d: invalid float constant %-25s\n\n" RESET,
                                                linenum, word);
                                return 0;
                        }
		 }
	      else
		{
		  int i, valid = 1;
		  for (i = 0; i < len; i++)
		    {
		      if (!isdigit (word[i]))
			{
			  valid = 0;
			  break;
			}
		    }
		  if (valid)
		    printf (WHITE "NUMBER CONSTANT : %-25s\n\n" RESET, word);
		  else
		    {


		      if (isalpha (word[1]) || strchr (word, '_'))
			{
			  printf (RED
				  "COMPILER ERROR at line %d: invalid identifier %-25s\n\n"
				  RESET, linenum, word);
			}
		      else
			{
			  printf (RED
				  "COMPILER ERROR at line %d: invalid number constant %-25s\n\n"
				  RESET, linenum, word);
			}
		      return 0;
		    }
		}
	    }
	  else if (isdigit (word[0]))
	    {			// plain decimal integer
	      printf (WHITE "NUMBER CONSTANT : %-25s\n\n" RESET, word);
	    }
	  else if (isIdentifier (word))//identifers or variables 
	    {
	      printf (YELLOW "IDENTIFIER : %-25s\n\n" RESET, word);
	    }
	  else//unknown errors beyond the above error checking leads to this
	    {
	      printf (RED "ERROR/UNKNOWN at line %d: %-25s\n\n" RESET,
		      linenum, word);
	      return 0;
	    }
	}
    }
  fclose (fp);
  // report unclosed brackets (opened but not closed)
  for (int i = 0; i < roundTop; i++)
    {
      printf (RED "COMPILER ERROR: unclosed '(' opened at line %d\n\n" RESET,
	      roundPos[i]);
      return 0;
    }
  for (int i = 0; i < curlyTop; i++)
    {
      printf (RED "COMPILER ERROR: unclosed '{' opened at line %d\n\n" RESET,
	      curlyPos[i]);
      return 0;
    }
  for (int i = 0; i < squareTop; i++)
    {
      printf (RED "COMPILER ERROR: unclosed '[' opened at line %d\n\n" RESET,
	      squarePos[i]);
      return 0;
    }
  return 0;
}

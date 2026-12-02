#include "header.h"
//Check whether the given word is a C keyword
int is_keyword(const char *word)
{
    static const char *keywords[] =
    {
        "auto", "break", "case", "char", "const",
        "continue", "default", "do", "double",
        "else", "enum", "extern", "float", "for",
        "goto", "if", "int", "long", "register",
        "return", "short", "signed", "sizeof",
        "static", "struct", "switch", "typedef",
        "union", "unsigned", "void", "volatile",
        "while"
    };
    //Find the number of keywords
    int n = sizeof(keywords) / sizeof(keywords[0]);
    //Compare the given word with every keyword
    for (int i = 0; i < n; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}
//Check whether the character is a symbol
int is_symbol(char ch)
{
    static const char symbols[] = "(){}[];,:";
    int i;
    for (i = 0; symbols[i] != '\0'; i++)
    {
        if (symbols[i] == ch)
            return 1;
    }

    return 0;
}
//Check whether the character can be an operator
int is_operator_char(char ch)
{
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' || ch == '!' || ch == '<' || ch == '>' || ch == '&' || ch == '|' || ch == '^' || ch == '%');
}
//Read the input file and identify different types of tokens
void tokenize(FILE *fp, FILE *out)
{
    int ch;
    int is_header = 0;
    //Read the file character by character
    while ((ch = fgetc(fp)) != EOF)
    {
        // White space 
        if (isspace((unsigned char)ch))
        {
            fputc(ch, out);
            continue;
        }

        // Comments and division operator 
        if (ch == '/')
        {
            int next = fgetc(fp);

            // Single line comment
            if (next == '/')
            {
                fprintf(out, "<span class=\"comment\">//");

                while ((ch = fgetc(fp)) != EOF && ch != '\n')
                    fputc(ch, out);

                fprintf(out, "</span>\n");
                continue;
            }

            // Multi line comment 
            if (next == '*')
            {
                int prev = 0;

                fprintf(out, "<span class=\"comment\">/*");

                while ((ch = fgetc(fp)) != EOF)
                {
                    fputc(ch, out);

                    if (prev == '*' && ch == '/')
                        break;

                    prev = ch;
                }

                fprintf(out, "</span>");
                continue;
            }

            if (next != EOF)
                ungetc(next, fp);

            fprintf(out, "<span class=\"operator\">/</span>");
            continue;
        }

        // Preprocessor directive 
        if (ch == '#')
        {
            char buffer[64];
            int i = 0;

            buffer[i++] = ch;
            //Read the directive name
            while ((ch = fgetc(fp)) != EOF && isalpha((unsigned char)ch))
            {
                if (i < 63)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';

            fprintf(out,"<span class=\"preprocess_dir\">%s</span>",buffer);
            //Check whether the directive is #include
            if (strcmp(buffer, "#include") == 0)
                is_header = 1;

            if (ch != EOF)
                ungetc(ch, fp);

            continue;
        }

        // Header file 
        if (is_header && ch == '<')
        {
            fprintf(out, "<span class=\"header_file\">&lt;");

            while ((ch = fgetc(fp)) != EOF && ch != '>')
                fputc(ch, out);

            fprintf(out, "&gt;</span>");

            is_header = 0;
            continue;
        }

        if (is_header && ch == '"')
        {
            fprintf(out, "<span class=\"header_file\">\"");

            while ((ch = fgetc(fp)) != EOF && ch != '"')
                fputc(ch, out);

            fprintf(out, "\"</span>");

            is_header = 0;
            continue;
        }

        // String constant
        if (ch == '"')
        {
            fprintf(out, "<span class=\"string\">\"");
            //Read characters until closing quote
            while ((ch = fgetc(fp)) != EOF && ch != '"')
                fputc(ch, out);

            fprintf(out, "\"</span>");
            continue;
        }

        // Character constant 
        if (ch == '\'')
        {
            fprintf(out, "<span class=\"ascii_char\">'");
            //Read characters until closing quote
            while ((ch = fgetc(fp)) != EOF && ch != '\'')
                fputc(ch, out);

            fprintf(out, "'</span>");
            continue;
        }

        // Numeric constant 
        if (isdigit((unsigned char)ch))
        {
            fprintf(out, "<span class=\"numeric_constant\">");
            //Read digits and decimal point
            while (isdigit((unsigned char)ch) || ch == '.')
            {
                fputc(ch, out);
                ch = fgetc(fp);
            }

            fprintf(out, "</span>");

            if (ch != EOF)
                ungetc(ch, fp);

            continue;
        }

        // Keyword or Identifier
        if (isalpha((unsigned char)ch) || ch == '_')
        {
            char buffer[256];
            int i = 0;

            buffer[i++] = ch;

            while (1)
            {
                ch = fgetc(fp);

                if (isalnum((unsigned char)ch) || ch == '_')
                {
                    if (i < 255)
                        buffer[i++] = ch;
                }
                else
                {
                    break;
                }
            }

            buffer[i] = '\0';
            //Check whether the word is a keyword
            if (is_keyword(buffer))
            {
                fprintf(out,"<span class=\"reserved_key1\">%s</span>",buffer);
            }
            else
            {
                fprintf(out,"<span class=\"identifier\">%s</span>", buffer);
            }

            if (ch != EOF)
                ungetc(ch, fp);

            continue;
        }

        // Operators 
        if (is_operator_char(ch))
        {
            int next = fgetc(fp);
            char op[3];

            op[0] = ch;
            op[1] = next;
            op[2] = '\0';

            if (strcmp(op, "==") == 0 ||strcmp(op, "!=") == 0 ||strcmp(op, "<=") == 0 ||strcmp(op, ">=") == 0 ||strcmp(op, "+=") == 0 ||strcmp(op, "-=") == 0 ||strcmp(op, "*=") == 0 ||strcmp(op, "/=") == 0 ||strcmp(op, "&&") == 0 ||strcmp(op, "||") == 0)
            {
                fprintf(out,"<span class=\"operator\">%s</span>",op);
            }
            else
            {
                if (next != EOF)
                    ungetc(next, fp);

                fprintf(out,"<span class=\"operator\">%c</span>",ch);
            }

            continue;
        }

        // Symbols 
        if (is_symbol(ch))
        {
            fprintf(out,"<span class=\"symbol\">%c</span>",ch);
            continue;
        }

        //Convert HTML special characters
        if (ch == '<')
            fprintf(out, "&lt;");
        else if (ch == '>')
            fprintf(out, "&gt;");
        else if (ch == '&')
            fprintf(out, "&amp;");
        else
            fputc(ch, out);
    }
}
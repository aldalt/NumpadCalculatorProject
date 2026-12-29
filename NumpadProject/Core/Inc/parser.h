// Parser.h
// By Alexander Alt

#ifndef __PARSER_H__
#define __PARSER_H__

#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>

#include "main.h"

#define MAXTOKENS  64
#define PI         3.14159265358979323846
#define E          2.71828182845904523536

typedef enum {
	TokNumber,
	TokAdd,
	TokSubtract,
	TokMultiply,
	TokDivide,
	TokExponent,
	TokFactorial,
	TokNegative,
	TokLeftParen,
	TokRightParen,
	TokSine,
	TokCosine,
	TokTangent,
	TokInvSin,
	TokInvCos,
	TokInvTan,
	TokLog,
	TokLn,
	TokSqrt
} TokenType;

typedef struct {
	TokenType Type;
	double Value;
} Token; // Individual token element for the stack

typedef struct {
	Token Tokens[MAXTOKENS];
	int16_t Top;
} TokenStack; // The token stack, which is array based to save memory

void StackPush(TokenStack* Stack, Token NewToken);
Token StackPull(TokenStack* Stack);
bool IsStackEmpty(TokenStack* Stack);
Token StackPeek(TokenStack* Stack);
uint8_t GetPrecedence(Token CurrentToken);
bool IsRightAssociative(Token CurrentToken);
double Factorial(double Number);
uint16_t Tokenizer(const char *InputString, Token Infix[]);
uint16_t ShuntingYard(Token Infix[], uint16_t InfixCount, Token Postfix[]);
uint8_t Evaluate(Token Postfix[], bool DegreeMode, double * Result, uint16_t PostfixCount);


#endif

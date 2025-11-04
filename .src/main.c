#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_COUNT 15'000
#define MAX_SUCCESSOR_COUNT MAX_WORD_COUNT / 2

char book[] = {
#embed "pg84.txt" /// Stores the content of the file as an array of chars.
    , '\0'};      /// Makes `book` a string.

/// Array of tokens registered so far.
/// No duplicates are allowed.
char *tokens[MAX_WORD_COUNT];
/// `tokens`'s current size
size_t tokens_size = 0;

/// Array of successor tokens
/// One token can have many successor tokens. `succs[x]` corresponds to
/// `token[x]`'s successors.
/// We store directly tokens instead of token_ids, because we will directly
/// print them. If we wanted to delete the book, then it would make more sense
/// to store `token_id`s
char *succs[MAX_WORD_COUNT][MAX_SUCCESSOR_COUNT];
/// `succs`'s current size
size_t succs_sizes[MAX_WORD_COUNT];

/// Overwrites non-printable characters in `book` with a space.
/// Non-printable characters may lead to duplicates like
/// `"\xefthe" and "the"` even both print `the`.
void replace_non_printable_chars_with_space()
{
  // YOUR CODE HERE
  for (size_t i = 0; i < strlen(book); i++)
    if (!isprint(book[i]))
      book[i] = ' ';
}

/// Returns the id (index) of the token, creating it if necessary.
///
/// Returns token id if token exists in \c tokens, otherwise creates a new entry
/// in \c tokens and returns its token id.
///
/// \param token token to look up (or insert)
/// \return Index of `token` in \c tokens array
size_t token_id(char *token_)
{
  size_t id;
  for (id = 0; id < tokens_size; ++id)
  {
    if (strcmp(tokens[id], token_) == 0)
    {
      return id;
    }
  }
  tokens[id] = token_;
  ++tokens_size;
  return id;
}

/// Appends the token \c succ to the successors list of \c token.
void append_to_succs(char *token_, char *succ_)
{
  auto next_empty_index_ptr = &succs_sizes[token_id(token_)];

  if (*next_empty_index_ptr >= MAX_SUCCESSOR_COUNT)
  {
    printf("Successor array full.");
    exit(EXIT_FAILURE);
  }

  succs[token_id(token_)][(*next_empty_index_ptr)++] = succ_;
}

/// Creates tokens on \c book and fills \c tokens and \c succs using
/// the functions \c token_id and \c append_to_succs.
void tokenize_and_fill_succs(char *delimiters_, char *str_)
{
  // YOUR CODE HERE :/

  char *token;
  char *prev = NULL;

  token = strtok(str_, delimiters_);
  while (token)
  {
    // register token in tokens[] 
    token_id(token);

    // dont assign the first token to a token that does note exist
    if (prev != NULL)
      append_to_succs(prev, token);

    // assign token to prev tolen
    prev = token;
    token = strtok(NULL, " ");
  }
}

/// Returns last character of a string
char last_char(char *str_)
{
  // YOUR CODE HERE
  return str_[strlen(str_) - 1];
}

/// Returns whether the token ends with `!`, `?` or `.`.
bool token_ends_a_sentence(char *token_)
{
  // YOUR CODE HERE
  if (last_char(token_) == '!' || last_char(token_) == '?' || last_char(token_) == '.')
    return true;
  return false;
}

/// Returns a random `token_id` that corresponds to a `token` that starts with a
/// capital letter.
/// Uses \c tokens and \c tokens_size.
size_t random_token_id_that_starts_a_sentence()
{
  // YOUR CODE HERE
  while (true)
  {
    size_t token_index = rand() % tokens_size;
    if (isupper(tokens[token_index][0]))
      return token_index;
  }
}

/// Generates a random sentence using \c tokens, \c succs, and \c succs_sizes.
/// The sentence array will be filled up to \c sentence_size-1 characters using
/// random tokens until:
/// - a token is found where \c token_ends_a_sentence
/// - or more tokens cannot be concatenated to the \c sentence anymore.
/// Returns the filled sentence array.
///
/// @param sentence array what will be used for the sentence.
///
///                  Will be overwritten. Does not have to be initialized.
/// @param sentence_size
/// @return input sentence pointer
char *generate_sentence(char *sentence_, size_t sentence_size_)
{
  size_t current_token_id = random_token_id_that_starts_a_sentence();
  auto token = tokens[current_token_id];

  sentence_[0] = '\0';
  strcat(sentence_, token);
  if (token_ends_a_sentence(token))
    return sentence_;

  // Calculated sentence length for the next iteration.
  // Used to stop the loop if the length exceeds sentence size
  size_t sentence_len_next;
  // Concatenates random successors to the sentence as long as
  // `sentence` can hold them.
  do
  {
    // YOUR CODE HERE

    // no successors available -> stop
    if (succs_sizes[current_token_id] == 0)
      break;

    // pick random successor and advance current token
    size_t succ_index = rand() % succs_sizes[current_token_id];
    char *next_token = succs[current_token_id][succ_index];
    current_token_id = token_id(next_token);

    // compute new length
    sentence_len_next = strlen(sentence_) + strlen(next_token);

    // append token
    strcat(sentence_, " ");
    strcat(sentence_, next_token);

    // stop is length limit reached
    if (sentence_len_next >= sentence_size_)
      break;

    // stop early if token ends a sentence
    if (token_ends_a_sentence(next_token))
      break;

  } while (sentence_len_next < sentence_size_ - 1);
  return sentence_;
}

int main()
{
  replace_non_printable_chars_with_space();

  char *delimiters = " \n\r";
  tokenize_and_fill_succs(delimiters, book);

  char sentence[1000];
  srand(time(nullptr)); // Be random each time we run the program

  // Generate sentences until we find a question sentence.
  puts("");
  do
  {
    generate_sentence(sentence, sizeof sentence);
  } while (last_char(sentence) != '?');
  puts(sentence);
  puts("");

  // Initialize `sentence` and then generate sentences until we find a sentence
  // ending with an exclamation mark.
  do
  {
    generate_sentence(sentence, sizeof sentence);
  } while (last_char(sentence) != '!');
  puts(sentence);
  puts("");
}
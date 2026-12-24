#ifndef ABSTRACTINTERP4COMMAND_HH
#define ABSTRACTINTERP4COMMAND_HH

#include "Scene.hh"
#include "string"
#include "ComChannel.hh"

/*!
 * \file 
 * \brief Zawiera definicję klasy abstrakcyjnej AbstractInterp4Command
 *
 *  Zawiera definicję klasy abstrakcyjnej AbstractInterp4Command.
 *  Wyznacza ona niezbędny interfejs klas pochodnych.
 */

 /*!
  * \brief Definiuje interfejs interpretera polecenia.
  *
  * Definiuje interfejs interpretera polecenia udostępnianego
  * przez daną wtyczkę.
  */
class AbstractInterp4Command {
public:
  virtual ~AbstractInterp4Command() {}
    
  /*!
   * \brief Wyświetla składnię polecenia
  */
  virtual void PrintSyntax() const = 0;

  // zwraca nazwe polecenia
  virtual const char* GetCmdName() const = 0;

  // wyswietla poprawna skladnie polecenia
  virtual void PrintCmd() const = 0;

  // czyta parametry do wtyczki
  virtual bool ReadParams(std::istream &rStrm_CmdList) = 0;

  // wykonuje zadanie wtyczki
  virtual bool ExecCmd(Scene &Scn, ComChannel &Channel) = 0;
};

#endif
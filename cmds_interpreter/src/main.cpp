#include "ProgramInterpreter.hh"
#include <thread>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Brak ścieżki do katalogu config!" << std::endl;
    return 1;
  }

  g3d::Vector::SetDisplayPrecision(4);
  ProgramInterpreter program;

  if (!program.Init(argv[1])) { return 1; }

  std::thread t1(&ProgramInterpreter::ExecProgram, &program, "polecenia1.txt");
  std::thread t2(&ProgramInterpreter::ExecProgram, &program, "polecenia2.txt");

  t1.join();
  t2.join();

  program.CloseConnection();

  return 0;
}
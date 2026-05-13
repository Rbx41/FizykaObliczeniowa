/*
  Utworzono 4-10-2020 na zajęcia "Obliczeniowa fizyka gier"
  przez Tomasz Karpiuk.

  Silnik gier na zajęcia.
  Interfejs klasy Application. Obiekt odpowiadający za główne
  okno aplikacji.
*/

#ifndef APPLICATION_H
#define APPLICATION_H

#include "GameObject.h"

class Application
{
 public:
  /* Init application, should be called before Run */
  static bool Init();
  /* Run the main loop */
  static void Run();
  /* Call at the end */
  static void Close();
  static void PollEvents();// Poll (process) events
  /* Update all subsystems */
  static void Update(double dt_);

  static void RegisterGameObject(GameObject* gameObject_);
  static void UnregisterGameObject(GameObject* gameObject_);

  static const unsigned char* currKeyStates;
  static double fpsTimerSpan;
  /*
     Other functions to controll or get info about application
     SetFullScreen, etc. ...
  */
};

#endif

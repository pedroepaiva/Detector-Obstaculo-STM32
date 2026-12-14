/****************************************************************************
 * blinky.c
 *
 *   Copyright (C) 2021 Daniel P. Carvalho. All rights reserved.
 *   Authors: Daniel P. Carvalho <daniel.carvalho@ufu.br>
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <stdint.h>

#include "arduino.h"

void setup(void)
{
  pinMode(0, OUTPUT);
}

void loop(void)
{
  /* Liga LED */
  digitalWrite(0, LOW);

  /* Delay */
  for (int i = 0; i < 50000; i++);

  /* Desliga LED */
  digitalWrite(0, HIGH);

  /* Delay */
  for (int i = 0; i < 50000; i++);
}

/*!
  \brief Funkcje rozwiązujące zderzenie impulsowo.
  \details Funkcje rozwiązujące zderzenie impulsowo.
  \author Tomasz Karpiuk
  \date 13-12-2018
  \copyright GNU Public License.
*/

#ifndef IMPULSE_SOLVERS_H
#define IMPULSE_SOLVERS_H

#include "../../../thirdparty/glm/glm.hpp"

/*!
  \brief Funkcja znajdująca nowe prędkości po zderzeniu przy założeniu,
  że zderzenie jest natychmiastowe. Podejście impulsowe.
*/
void
VImpulsePointPoint(
  glm::vec3 &n_, /*!< kierunek zderzenia, zakładamy że zwrot
					         jest od puntku 1 do punktu 2
				          */
	glm::vec3 &v1_, //!< prędkość punktu 1
	float im1_, //!< odwrotność masy punktu 1
  float rs1_, /*!< współczynnik odzyskania prędkości
				      po zderzeniu dla punktu 1, wartość rs1_ = 1.
				      oznacza zderzenie całkowicie sprężyste,
				      wartość rs1_ = 0. oznacza odbicie całkowicie
				      niesprężyste, wartości z przedziału (0.,1.)
				      sytuacje pośrednie
				    */
  glm::vec3 &v2_, //!< prędkość punktu 2
	float im2_, //!< odwrotność masy punktu 2
	float rs2_ /*!< współczynnik odzyskania prędkości
				     po zderzeniu dla punktu 2, wartość rs1_ = 1.
				     oznacza zderzenie całkowicie sprężyste,
				     wartość rs1_ = 0. oznacza odbicie całkowicie
				     niesprężyste, wartości z przedziału (0.,1.)
				     sytuacje pośrednie
				   */
);

/*!
  \brief Funkcja znajdująca nowe położenia po zderzeniu przy założeniu,
  że zderzenie jest natychmiastowe. Podejście impulsowe.
 */
void
PImpulsePointPoint(
  glm::vec3 &n_, /*!< kierunek zderzenia, zakładamy że zwrot
					         jest od puntku 1 do punktu 2
				          */
	float d_, //!< głębokość penetracji
  glm::vec3 &r1_, //!< położenie punktu 1
  float im1_, //!< odwrotność masy punktu 1
	glm::vec3 &r2_, //!< położenie punktu 2
	float im2_ //!< odwrotność masy punktu 2
);



void
VImpulseRigidRigid(
 glm::vec3 &n_,
float d_,
glm::vec3 &r1_,
glm::vec3 &v1_,
float im1_,
float m1_,
float Cr1_,
glm::vec3 &r2_,
glm::vec3 &v2_,
float im2_,
float m2_,
float Cr2_

);



#endif

#include "ImpulseSolvers.h"

#include <iostream>


/*!
  Funkcja znajdująca nowe prędkości po zderzeniu przy założeniu,
  że zderzenie jest natychmiastowe. Jest to podejście impulsowe.
 */
void
VImpulsePointPoint(
  glm::vec3 &n_,
	glm::vec3 &v1_,
	float im1_,
  float rs1_,
  glm::vec3 &v2_,
	float im2_,
	float rs2_
)
{
  float vv1 = glm::dot(v1_, n_);
  glm::vec3 v1t = v1_ - vv1 * n_;
  float vv2 = glm::dot(v2_, n_);
  glm::vec3 v2t = v2_ - vv2 * n_;

  if( (im1_ > 0.f) && (im2_ > 0.f) ){

    float m1 = 1.f / im1_;
    float m2 = 1.f / im2_;
    float im = 1.f / (m1 + m2);
    /*
    std::cout << "m1 = " << m1 << std::endl;
    std::cout << "m2 = " << m2 << std::endl;
    std::cout << "im = " << im << std::endl;
    */
    float VV1 = (2.f * m2 * vv2 + (m1 - m2) * vv1) *
      im * rs1_;
    float VV2 = (2.f * m1 * vv1 + (m2 - m1) * vv2) *
      im * rs2_;
    v1_ = VV1 * n_ + v1t;
    v2_ = VV2 * n_ + v2t;

  } else if( (im1_ > 0.f) && (im2_ == 0.f) ){

    v1_ = (2.f * vv2 - rs1_ * vv1) * n_ + v1t;

  } else if( (im1_ == 0.f) && (im2_ > 0.f) ){

    v2_ = (2.f * vv1 - rs2_ * vv2) * n_ + v2t;

  } else if( (im1_ == 0.f) && (im2_ == 0.f) ){

    v1_ = rs1_ * vv2 * n_ + v1t;
    v2_ = rs2_ * vv1 * n_ + v2t;

  }

}// End of VImpulsePointPoint function


/*!
  Funkcja znajdująca nowe położenia po zderzeniu przy założeniu,
  że zderzenie jest natychmiastowe. Podejście impulsowe.
*/
void
PImpulsePointPoint(
  glm::vec3 &n_,
	float d_,
  glm::vec3 &r1_,
  float im1_,
	glm::vec3 &r2_,
	float im2_
)
{
  if( (im1_ > 0.f) && (im2_ > 0.f) ){

    float m1 = 1.f / im1_;
    float m2 = 1.f / im2_;
    float M = m1 + m2;
    float c1 = m2 / M;
    float c2 = m1 / M;
    /*
    std::cout << "m1 = " << m1 << std::endl;
    std::cout << "m2 = " << m2 << std::endl;
    std::cout << "M = " << M << std::endl;
    std::cout << "c1 = " << c1 << std::endl;
    std::cout << "c2 = " << c2 << std::endl;
    */
    r1_ -= c1 * d_ * n_;
    r2_ += c2 * d_ * n_;

  } else if( (im1_ > 0.f) && (im2_ == 0.f) ){

    r1_ -= d_ * n_;

  } else if( (im1_ == 0.f) && (im2_ > 0.f) ){

    r2_ += d_ * n_;

  } else if( (im1_ == 0.f) && (im2_ == 0.f) ){

    r1_ -= 0.5f * d_ * n_;
    r2_ += 0.5f * d_ * n_;

  }

}// End of PImpulsePointPoint function



glm::vec3 safeNormalize(const glm::vec3& vec) {
    float len = glm::length(vec);

    if (len > std::numeric_limits<float>::epsilon()) {
        return vec / len; 
    }
    
    
    return glm::vec3(0.0f);
}



float safeAcos(glm::vec3 v, glm::vec3 n_){

  if (glm::length(v) > std::numeric_limits<float>::epsilon() )
  {
    return acos(glm::dot(v,n_)/ (glm::length(v) *glm::length(n_)));
  }
  else{
    return 0.f;
  }

}

float getDirection(glm::vec3 v_,glm::vec3 dif){
   if (glm::dot(v_ , dif) < 0.f)
        return -1;
    return 1; 
}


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
)
{
   
    glm::vec3 v1_norm = safeNormalize(v1_);
    glm::vec3 v2_norm = safeNormalize(v2_);

  
    float alfa1 = safeAcos(v1_norm, n_);
    float alfa2 = safeAcos(v2_norm, n_);

    glm::vec3 v1t = v1_- n_*float(glm::length(v1_)*cos(alfa1));
    float v1n_ = glm::length(v1_ - v1t) ;
    v1n_ *=  getDirection(v1_ - v1t,r2_-r1_);

    
    glm::vec3 v2t = v2_- n_* float(glm::length(v2_)*cos(alfa2));
    float v2n_ = glm::length(v2_ - v2t);
    v2n_ *= getDirection(v2_ - v2t,r2_-r1_);

    //std::cout<<"Po " <<v2_.x <<" "<<v2_.y <<" " <<v2_.z <<" \n";
  
    float v1n = 1/(m1_+m2_)*(2*m2_*v2n_ +(m1_-m2_)*v1n_)*Cr1_;
    float v2n = 1/(m1_+m2_)*(2*m1_*v1n_ +(m2_-m1_)*v2n_)*Cr2_;


  if ((im1_ > 0.f) && (im2_ > 0.f)) {

    r1_ +=  -d_*n_* m2_/(m1_+m2_);
    r2_ +=   d_*n_* m1_/(m1_+m2_);
  

    v1_ = v1n*n_ + v1t;
    v2_ = v2n*n_ + v2t;

 

  }

  else if ((im1_ > 0.f) && (im2_ == 0.f) ) {
    r1_ += -d_*n_; 
    v1_ = (2*v2n-v1n)*n_+v1t;

  }
  else if ((im2_ > 0.f) && (im1_ == 0.f) ) {
    r2_ +=  d_*n_;

    std::cout<<"Przed " <<v2_.x <<" "<<v2_.y <<" " <<v2_.z <<" \n";
    v2_ = (2*v1n_-v2n_)*n_+v2t;
    std::cout<<"Po " <<v2_.x <<" "<<v2_.y <<" " <<v2_.z <<" \n";
  

  }


}
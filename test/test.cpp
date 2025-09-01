#include "engine.h"
#include <iostream>
/*
TEST(TestCaseName, TestName) {
  EXPECT_EQ(1, 1);
  EXPECT_TRUE(true);
}
*/
int main() {
   //run all tests
   int status = 0;

   status |= Eng::Node::test();
   status |= Eng::Mesh::test();
   status |= Eng::Light::test();
   status |= Eng::Texture::test();
   status |= Eng::Material::test();

   std::cout << "Funziona" << std::endl;

   return status;
}

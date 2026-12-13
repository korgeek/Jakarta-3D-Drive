#include "metal.hpp"
#include "city.hpp"
int main(){
    setenv("AUDIT","1",1);
    makeCity();
    for(int i=0;i<1710;i++){
      float t=(i+.5f)/30;
      sceneAt(t,driver(t).p);
    }
}

#pragma once
#include "lighting.hpp"
#include "garden.hpp"
#include "island.hpp"
#include "streets.hpp"
#include "architecture.hpp"
#include "podium.hpp"
#include "ground.hpp"
#include "traffic.hpp"
#include "refinement.hpp"
#include "winter.hpp"
int district,firstMovable;
void makeCity(){
 load();district=beginMesh();
 if(studio<0){street();buildings();selamat();transit();details();grandHyatt();mall();streetfront();approach();eastFrontage();if(afterDark)fixtures();}
 else box(v(0,-.06,0),v(130,.12,130),WALL,rgb(0xc3c1b9));
 endMesh();place(district);
 if(studio<0){vegetation();easternPlanting();guardPlants();}
 if(winter)winterScenes();
 firstMovable=meshes.size();cars();publicFleet();figures();cabinId=beginMesh();interior();endMesh();
}
void sceneAt(float t,V eye){
 traveling.clear();
 for(unsigned j=firstMovable;j<meshes.size();j++)meshes[j].poses.clear();
 if(studio==6)bike({},0,graphite,0,0);else if(studio>=0)driveCar(studio,{},0,studio==1?graphite:studio==2?porcelain:rgb(0xa9a8a3),0);else traffic(t,eye);
}

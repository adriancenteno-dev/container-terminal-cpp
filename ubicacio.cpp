#include <esin/error>
#include <esin/util>
#include "ubicacio.hpp"

//Pre: cert
//Post: Constructora. Crea la ubicació <i, j, k>. Genera un error amb codi 
//      UbicacioIncorrecta si <i, j, k> no pertany a {<u, v, w> | u >= 0 , v >= 0 , w >= 0} 
//      o a {<−1, 0, 0>, <−1, −1, −1>}
//Cost: Θ(1)
ubicacio::ubicacio(int i, int j, int k){
  if ((i < 0 or j < 0 or k < 0) and not (i == -1 and j == 0 and k == 0) and not (i == -1 and j == -1 and k == -1)) {
    throw error(UbicacioIncorrecta);
  }
  
  _filera = i;
  _placa = j;
  _pis = k;
}

//=======================================================
//Pre: cert
//Post: Constructora per copia. Crea un objecte de tipus ubicació igual a u
//Cost: Θ(1)
ubicacio::ubicacio(const ubicacio& u){
  _filera = u._filera;
  _placa = u._placa;
  _pis = u._pis;
}

//=======================================================
//Pre: cert
//Post: Operador d'assignació. Si l'objecte a assignar i el p.i.
//      si són diferents, els atributs de l'ubicacio passen a tenir els mateixos
//      valors que els de u. retorna una referència a l'objecte actual
//Cost: Θ(1)
ubicacio& ubicacio::operator=(const ubicacio& u){
  if(this != &u){
    _filera = u._filera;
    _placa = u._placa;
    _pis = u._pis;
  }
  return *this;
}

//=======================================================
//Destructora
//Cost: Θ(1). No es fa res ja que no s'usa memòria dinàmica
ubicacio::~ubicacio() noexcept{}

//=======================================================
//Pre: cert
//Post: retorna el valor enter de _filera
//Cost: Θ(1)
int ubicacio::filera() const noexcept{
  return _filera;
}

//=======================================================
//Pre: cert
//Post: retorna el valor enter de _placa
//Cost: Θ(1)
int ubicacio::placa() const noexcept{
  return _placa;
}

//=======================================================
//Pre: cert
//Post: retorna el valor enter de _pis
//Cost: Θ(1)
int ubicacio::pis() const noexcept{
  return _pis;
}

//=======================================================
//Pre: cert
//Post: retorna true si tots els atributs del p.i. (_filera, _placa i _pis)
//      son iguals als de l'ubicacio u, false si n'hi ha algun que no
//Cost: Θ(1)
bool ubicacio::operator==(const ubicacio &u) const noexcept{
  bool eq;
  if((_filera == u._filera) and (_placa == u._placa) and (_pis == u._pis)){
    eq = true;
  }else eq = false;
  
  return eq;
}

//=======================================================
//Pre: cert
//Post: true --> si algun dels atributs del p.i. (_filera, _placa o _pis) es diferent al de l'ubicacio u
//      false --> si tots son iguals
//Cost: Θ(1)
bool ubicacio::operator!=(const ubicacio &u) const noexcept{
  bool eq;
  
  if((_filera == u._filera) and (_placa == u._placa) and (_pis == u._pis)){
    eq = true;
  }else eq = false;
  
  return !eq;
}

//=======================================================
//Pre: cert
//Post: retorna true si el conjunt d'atributs de l'ubicacio p.i. <_filera, _placa, _pis>,
//es menor al de l'ubicació u. Si _filera es igual, _placa ha de ser menor, i si _placa
//es igual, _pis ha de ser menor. retorna false si alguna d'aquestes condicions no es compleix
//Cost: Θ(1)
bool ubicacio::operator<(const ubicacio &u) const noexcept{
  bool men;
  if(_filera < u._filera){
    men = true;
  }else if((_filera == u._filera)and(_placa < u._placa)){
    men = true;
  }else if((_filera == u._filera)and(_placa == u._placa)and(_pis < u._pis)){
    men = true;
  }else men = false;
  
  return men;
}

//=======================================================
//Pre: cert
//Post: retorna cert si i només si la filera (_filera) del p.i. és més petita
//que la de u o si les dues fileres són iguals i la placa (_placa) del p.i.
//és més petita que la de u o si la filera i la placa són iguals i el pis
//(_pis) del p.i. és més petit o igual que el de u. retorna false en cas contrari.
//Cost: Θ(1)
bool ubicacio::operator<=(const ubicacio &u) const noexcept {
  bool res = false;

  if (_filera < u._filera) {
    res = true;
  }else if (_filera == u._filera) {
    if(_placa < u._placa) {
      res = true;
    }else if (_placa == u._placa) {
      res = (_pis <= u._pis);
    }else {
      res = false;
    }
  }else {
    res = false;
  }
  return res;
}

//=======================================================
//Pre: cert
//Post: retorna true si el conjunt d'atributs de l'ubicacio p.i. <_filera, _placa, _pis>,
//es major al de l'ubicació u. Si _filera es igual, _placa ha de ser major, i si _placa
//es igual, _pis ha de ser major. retorna false si alguna d'aquestes condicions no es compleix
//Cost: Θ(1)
bool ubicacio::operator>(const ubicacio &u) const noexcept{
  bool may;
  if(_filera > u._filera){
    may = true;
  }else if((_filera == u._filera)and(_placa > u._placa)){
    may = true;
  }else if((_filera == u._filera)and(_placa == u._placa)and(_pis > u._pis)){
    may = true;
  }else may = false;
  
  return may;
}

//=======================================================
//Pre: cert
//Post: retorna cert si i només si la filera (_filera) del p.i. és més gran
//que la de u o si les dues fileres són iguals i la placa (_placa) del p.i.
//és més gran que la de u o si la filera i la placa són iguals i el pis
//(_pis) del p.i. és més gran o igual que el de u. retorna false en cas contrari.
//Cost: Θ(1)
bool ubicacio::operator>=(const ubicacio &u) const noexcept {
  bool res = false;

  if (_filera > u._filera) {
    res = true;
  }else if (_filera == u._filera) {
    if(_placa > u._placa) {
      res = true;
    }else if (_placa == u._placa) {
      res = (_pis >= u._pis);
    }else {
      res = false;
    }
  }else {
    res = false;
  }
  return res;
}


#include "contenidor.hpp"

//Pre: cert
//Post: Constructora. Crea un contenidor amb matrícula m i longitud l.
//Es produeix un error amb codi MatriculaIncorrecta si m no és una
//seqüència de un o més caràcters, formada exclusivament per lletres
//majúscules i dígits. Es produeix un error amb codi LongitudIncorrecta
//si l no pertany a 10, 20, 30
//Cost: Θ(n) ... n = m.size()
contenidor::contenidor(const string &m, nat l){
  if(m.empty()) throw error(MatriculaIncorrecta);
  
  for(size_t i = 0; i < m.size(); ++i){
    if(not (('A' <= m[i] and m[i] <= 'Z') or ('0' <= m[i] and m[i] <= '9'))){
      throw error(MatriculaIncorrecta);
    }
  }
  
  if(l != 10 and l != 20 and l != 30) throw error(LongitudIncorrecta);
  
  _m = m;
  _l = l;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: Constructora per copia. Crea un objecte de tipus contenidor igual a u
//Cost: Θ(1)
contenidor::contenidor(const contenidor &u){
  _m = u._m;
  _l = u._l;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: Operador d'assignació. Si l'objecte a assignar i el p.i.
//      són diferents, els atributs del contenidor passen a tenir els mateixos
//      valors que els de u. retorna una referència a l'objecte actual
//Cost: Θ(1)
contenidor& contenidor::operator=(const contenidor &u){
  if (this != &u){
    _m = u._m;
    _l = u._l;
  }
  return *this;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Destructora
//Cost: Θ(1). No es fa res ja que no s'usa memòria dinàmica.
contenidor::~contenidor() noexcept{}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna el valor enter de _l (longitud)
//Cost: Θ(1)
nat contenidor::longitud() const noexcept{
  return _l;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna el string de _m (matricula)
//Cost: Θ(1)
string contenidor::matricula() const noexcept{
  return _m;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna true si tots els atributs del p.i. (_m i _l) son iguals
//      als del contenidor c, false si n'hi ha algun que no
//Cost: Θ(1)
bool contenidor::operator==(const contenidor &c) const noexcept{
  return ((_l == c._l) and (_m == c._m));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna true si algun dels atributs del p.i. (_m o _l)
//      es diferent al del contenidor c, false si tots son iguals
//Cost: Θ(1)
bool contenidor::operator!=(const contenidor &c) const noexcept{
  return ((_l != c._l) or (_m != c._m));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna cert si i només si la matrícula (_m) del p.i. és més petita
//      en ordre alfabètic que la de c o si les dues matrícules són iguals 
//      i la longitud (_l) del p.i. és més petita que la de c. retorna false en cas contrari
//Cost: Θ(1)
bool contenidor::operator<(const contenidor &c) const noexcept{
  bool es_menor = false;
  if(_m < c._m){
    es_menor = true;
  } else if(_m == c._m){
    es_menor = _l < c._l;
  }
  return es_menor;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna cert si i només si la matrícula (_m) del p.i. és més petita
//      en ordre alfabètic que la de c o si les dues matrícules són iguals 
//      i la longitud (_l) del p.i. és més petita que la de c, o les dues longituds també son iguals
//      retorna false en cas contrari
//Cost: Θ(1)
bool contenidor::operator<=(const contenidor &c) const noexcept{
  return (*this < c) or (*this == c);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna cert si i només si la matrícula (_m) del p.i. és més gran
//      en ordre alfabètic que la de c o si les dues matrícules són iguals 
//      i la longitud (_l) del p.i. és més gran que la de c. retorna false en cas contrari
//Cost: Θ(1)
bool contenidor::operator>(const contenidor &c) const noexcept{
  bool es_major = false;
  if(_m > c._m){
    es_major = true;
  } else if(_m == c._m){
    es_major = _l > c._l;
  }
  return es_major;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//Pre: cert
//Post: retorna cert si i només si la matrícula (_m) del p.i. és més gran
//      en ordre alfabètic que la de c o si les dues matrícules són iguals 
//      i la longitud (_l) del p.i. és més gran que la de c, o les dues longituds
//      també son iguals. retorna false en cas contrari
//Cost: Θ(1)
bool contenidor::operator>=(const contenidor &c) const noexcept{
  return (*this > c) or (*this == c);
}



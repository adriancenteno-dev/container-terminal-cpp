#include "terminal.hpp"
//################ ------- public methods------- #######################



//Constructor de la classe terminal.
//Inicialitza les dimensions de la terminal (_n, _m, _h) i l’estratègia
//Comprova la validesa dels paràmetres d’entrada
//Inicialitza el catàleg amb una capacitat proporcional al nombre màxim de contenidors,
//inicialitza l’àrea d’espera buida.
//reserva _grid (_alloc_grid) --> magatzem.
//Cost: Θ(_n*_h*_m) per la reserva de _grid
terminal::terminal(nat n, nat m, nat h, estrategia st) : _cat(n*m*h + 1){
  if (n == 0) throw error(NumFileresIncorr);
  _n = n;
  if (m == 0) throw error(NumPlacesIncorr);
  _m = m;
  if (h == 0 or h > HMAX) throw error(AlcadaMaxIncorr);
  _h = h;
  if (!(st == estrategia::FIRST_FIT or st == estrategia::LLIURE)) throw error(EstrategiaIncorr);
  _stra = st;
  
  _espera = list<string>();
  
  //Inicialitzem _grid a nullptr per garantir un estat consistent de l’objecte
  //en cas d’excepció durant la construcció --> permetre que el destructor alliberi memòria de manera segura
  _grid = nullptr;
  _alloc_grid(_n, _h, _m);
}

//********************************************************
//Constructor per còpia.
//Es copien tots els atributs lògics i es reserva una nova _grid --> mateixes dimensions que l’original.
//El contingut de la _grid es copia cell a cell --> garantir que els dos objectes siguin independents.
//El punter _grid s’inicialitza prèviament a nullptr per mantenir un estat consistent.
//Cost: Θ(_n*_h*_m)
terminal::terminal(const terminal& b) : _cat(b._cat){
  _n = b._n;
  _m = b._m;
  _h = b._h;
  _stra = b._stra;
  _ops_grua = b._ops_grua;
  _espera = b._espera;
  _grid = nullptr;
  
  _alloc_grid(_n, _h, _m);
  for (nat i = 0; i < _n; ++i){
    for (nat k = 0; k < _h; ++k){
      for (nat j = 0; j < _m; ++j){
        _grid[i][k][j] = b._grid[i][k][j];
      }
    }
  }
  
}

//********************************************************
//Operador d’assignació.
//Assigna a l’objecte actual una deep copy de l’objecte rebut
//Es comprova primer l’autoassignació. es copien tots els atributs lògics i es reserva una
//nova _grid amb les dimensions corresponents, copiant-ne el contingut cell a cell
//Cost: Θ(_n*_h*_m).
terminal& terminal::operator=(const terminal& b){
  
  if (this != &b){
     //s’allibera la memòria dinàmica associada a la _grid actual
     _free_grid();

    _n = b._n;
    _m = b._m;
    _h = b._h;
    _stra = b._stra;
    _ops_grua = b._ops_grua;
    _espera = b._espera;
    _cat = b._cat;
    
    _alloc_grid(_n, _h, _m);
    for (nat i = 0; i < _n; ++i){
      for (nat k = 0; k < _h; ++k){
        for (nat j = 0; j < _m; ++j){
          _grid[i][k][j] = b._grid[i][k][j];
        }
      }
    }
  }
  return *this;
}

//********************************************************
//Destructor de la classe terminal.
//Allibera la memòria dinàmica associada a la _grid
//Cost: Θ(_n*_h*_m) en cas que la graella estigui reservada.
terminal::~terminal() noexcept{
  _free_grid();
}





//********************************************************
//Insereix un contenidor a la terminal segons l’estratègia activa.
//Si existeix una ubicació vàlida al magatzem, el contenidor s’insereix a la primera
//posició admissible segons l’estratègia. Un cop inserit, s’intenta reinserir contenidors de l’àrea d’espera.
//Cap ubicació vàlida --> el contenidor s’envia a l’àrea d’espera.
//Pre: la matrícula del contenidor no existeix.
//Post: el contenidor queda emmagatzemat al magatzem o a l’àrea d’espera.
//Cost:
//cerca d’ubicació per inserir un contenidor --> recorre la _grid
//FIRST_FIT es proven filera-placa-pis: Θ(_n*_m*_h)
//En LLIURE, a més --> longitud del tram lliure (run) --> pitjor cas --> recórrer Θ(_m) places --> Θ(_n*_h*_m*_m).
//Després d’una inserció al magatzem --> intentar reinserir contenidors de
//l’àrea d’espera. pitjor cas --> es fan W=|_espera| intents addicionals,
//cadascun amb una cerca completa -->
//FIRST_FIT: Θ((W+1)*_n*_m*_h)
//LLIURE: Θ((W+1)_n*_h*_m*_m)
void terminal::insereix_contenidor(const contenidor &c){
  const string mat = c.matricula();
  const nat len_feet = c.longitud();
  
  if (_cat.existeix(mat)) throw error(MatriculaDuplicada);
  
  info_cont inf;
  inf._len = len_feet;
  inf._pos = ubicacio(-1, -1, -1);
  _cat.assig(mat, inf);
  
  //Cerca d’una ubicació vàlida segons l’estratègia activa
  const nat L = len_feet/10;
  
  nat i, k, j0;
  bool ok = false;
  if (_stra == estrategia::FIRST_FIT) ok = _find_first_fit(L, i, k, j0);
  else ok = _find_lliure(L, i, k, j0);
  
  //Inserció al magatzem o enviament a l’àrea d’espera
  if (ok) {
    _place(mat, i, k, j0, L);
    inf._pos = ubicacio((int)i, (int)j0, (int)k);
    _cat.assig(mat, inf);

    ++_ops_grua;
    
    //Intent de reinserció de contenidors de l’àrea d’espera
    if (_stra == estrategia::FIRST_FIT) _reinsert_waiting_first_fit();
    else _reinsert_waiting_lliure();
  
  }else {
    
    _espera.push_back(mat);
    inf._pos = ubicacio(-1, 0, 0);
    _cat.assig(mat, inf);
   }
}

//********************************************************
//Retira de la terminal el contenidor amb matrícula m
//Si el contenidor és a l’àrea d’espera --> s’elimina immediatament
//Si és al magatzem --> es mouen a l’àrea d’espera tots els contenidors necessaris per
//poder retirar-lo seguint l’ordre --> en cada pas es mou primer el contenidor sense cap altre a sobre
//amb ubicació mínima. Finalment, s’intenta reinserir contenidors de l’àrea d’espera
//Pre: Existeix un contenidor a la terminal amb matrícula m
//Post: La matrícula m ja no existeix a la terminal (s’ha eliminat de _cat).
//Cost:
//Si el contenidor és a l’àrea d’espera: Θ(|_espera|).
//Si el contenidor és al magatzem:
//Càlcul del conjunt de contenidors a retirar i ordre de retirada: cost polinòmic en el nombre de contenidors implicats.
//Reinserció des de l’àrea d’espera:
//FIRST_FIT: Θ(|_espera|*_n*_m*_h)
//LLIURE: Θ(|_espera|*_n*_h*_m*_m)

void terminal::retira_contenidor(const string &m) {
  if (!_cat.existeix(m)) throw error(MatriculaInexistent);

  info_cont inf = _cat[m];
  ubicacio u = inf._pos;
  
  //Cas: el contenidor és a l’àrea d’espera
  //Eliminació immediata de la llista d’espera i del catàleg
  bool done = false;
  if (u.filera() == -1 and u.placa() == 0 and u.pis() == 0) {
    bool erased = false;
    list<string>::iterator it = _espera.begin();
    while (it != _espera.end() and !erased) {
      if (*it == m) {
        _espera.erase(it);
        erased = true;
      } else {
        ++it;
      }
    }
    _cat.elimina(m);
    done = true;
  }

  //Cas: el contenidor és al magatzem
  //Es calcula el conjunt de contenidors que s’han de moure per poder retirar m
  if (!done) {
    //Dades bàsiques del contenidor objectiu
    const nat i0 = (nat)u.filera();
    const nat j0 = (nat)u.placa();
    const nat k0 = (nat)u.pis();
    const nat L0 = inf._len / 10;

    //S’obté el conjunt closure: tots els contenidors que bloquegen (directa o indirectament)
    //la retirada de m per superposició en planta i nivells superiors.
    const nat CAP = _n * _m * _h;

    string* closure = new string[CAP];
    nat nclosure = 0;

    string* queue = new string[CAP];
    nat qh = 0, qt = 0;

    
    closure[nclosure++] = m;
    queue[qt++] = m;

    
    while (qh < qt) {
      string cur = queue[qh++];
      info_cont cur_inf = _cat[cur];
      ubicacio cu = cur_inf._pos;

      if (cu.filera() >= 0) {
        const nat ii = (nat)cu.filera();
        const nat jj = (nat)cu.placa();
        const nat kk = (nat)cu.pis();
        const nat LL = cur_inf._len / 10;

        for (nat k = kk + 1; k < _h; ++k) {
          for (nat j = 0; j < _m; ++j) {
            if (_grid[ii][k][j]._left) {
              const string up = _grid[ii][k][j]._matricula;
              if (!up.empty()) {
                info_cont up_inf = _cat[up];
                const nat upL = up_inf._len / 10;

                if (_intersecta(j, j + upL, jj, jj + LL)) {
                  if (!array_contains(closure, nclosure, up)) {
                    closure[nclosure++] = up;
                    queue[qt++] = up;
                  }
                }
              }
            }
          }
        }
      }
    }
    
    bool finished = false;

    while (!finished) {
      bool found = false;
      string best;
      //Valor sentinella inicial per poder seleccionar la ubicació mínima
      //entre els candidats mitjançant comparacions successives.
      ubicacio best_u((int)_n, (int)_m, (int)_h);

      for (nat idx = 0; idx < nclosure; ++idx) {
        const string x = closure[idx];

        if (x != m) {
          info_cont xinf = _cat[x];
          ubicacio xu = xinf._pos;

          if (xu.filera() >= 0) {
            const nat xi = (nat)xu.filera();
            const nat xj = (nat)xu.placa();
            const nat xk = (nat)xu.pis();
            const nat xL = xinf._len / 10;

            bool blocked = false;

            for (nat idy = 0; idy < nclosure; ++idy) {
              const string y = closure[idy];

              if (!blocked and y != m and y != x) {
                info_cont yinf = _cat[y];
                ubicacio yu = yinf._pos;

                if (yu.filera() >= 0) {
                  if ((nat)yu.filera() == xi) {
                    const nat yj = (nat)yu.placa();
                    const nat yk = (nat)yu.pis();
                    const nat yL = yinf._len / 10;

                    if (yk > xk and _intersecta(yj, yj + yL, xj, xj + xL)) {
                      blocked = true;
                    }
                  }
                }
              }
            }

            if (!blocked) {
              ubicacio cand((int)xi, (int)xj, (int)xk);
              if (!found or cand < best_u) {
                found = true;
                best = x;
                best_u = cand;
              }
            }
          }
        }
      }

      if (!found) {
        finished = true;
      } else {
        info_cont binf = _cat[best];
        ubicacio bu = binf._pos;

        const nat bi = (nat)bu.filera();
        const nat bj = (nat)bu.placa();
        const nat bk = (nat)bu.pis();
        const nat bL = binf._len / 10;

        _clear(bi, bk, bj, bL);
        binf._pos = ubicacio(-1, 0, 0);
        _cat.assig(best, binf);

        _espera.push_back(best);
        ++_ops_grua;
      }
    }

    //Retirada del contenidor objectiu m del magatzem
    _clear(i0, k0, j0, L0);
    _cat.elimina(m);
    ++_ops_grua;
    
    if (_stra == estrategia::FIRST_FIT) _reinsert_waiting_first_fit();
    else _reinsert_waiting_lliure();

    delete[] closure;
    delete[] queue;
  }
}

//********************************************************
//<i,j,k> si és al magatzem ... <-1,0,0> si és a l’àrea d’espera.
//Si la matrícula no existeix <-1,-1,-1>
//Pre: cert
//Post: Retorna la ubicació actual del contenidor amb matrícula m
//Cost: Θ(1) (accés al catàleg).
ubicacio terminal::on(const string &m) const noexcept {
  ubicacio res(-1, -1, -1);
  
  if (_cat.existeix(m)) {
    info_cont inf = _cat[m];
    res = inf._pos;
  }
  
  return res;
}

//********************************************************
//Pre: Existeix un contenidor a la terminal amb matrícula m
// Post: Retorna la longitud associada a m (10, 20 o 30).
//Cost: Θ(1) (accés al catàleg).
nat terminal::longitud(const string &m) const{
  if (!_cat.existeix(m)) throw error(MatriculaInexistent);
  
  info_cont inf = _cat[m];
  return inf._len;
}

//********************************************************
//Pre: u és una ubicació vàlida del magatzem
//Post: m = matricula del contenidor que ocupa la ubicació u
//Cost: Θ(1)
void terminal::contenidor_ocupa(const ubicacio &u, string &m) const{
  int fi = u.filera();
  int pl = u.placa();
  int pi = u.pis();
  
  if (fi < 0 or pl < 0 or pi < 0) throw error(UbicacioNoMagatzem);
  if ((nat)fi >= _n or (nat)pl >= _m or (nat)pi >= _h) throw error(UbicacioNoMagatzem);

  m = _grid[(nat)fi][(nat)pi][(nat)pl]._matricula;
}

//********************************************************
//El mètode recorre totes les fileres i pisos i identifica trams consecutius de places
//lliures i suportades; si un tram té longitud exactament 1, incrementa el comptador de fragmentació.
//Pre: cert
//Post: Retorna el nombre de fragments del magatzem
//Cost: Θ(_n*_h*_m)
nat terminal::fragmentacio() const noexcept {
  nat frag = 0;
  for (nat i = 0; i < _n; ++i) {
    for (nat k = 0; k < _h; ++k) {
    
      nat j = 0;
      while (j < _m) {
        
        bool ok = (_grid[i][k][j]._matricula == "") and (k == 0 or _grid[i][k - 1][j]._matricula != "");
        
        if (ok){
          nat start = j;
          do{
            ++j;
          }while (j < _m and _grid[i][k][j]._matricula == "" and (k == 0 or _grid[i][k - 1][j]._matricula != ""));
          
          nat run = j - start;
          if (run == 1) ++frag;
        }else{
          ++j;
        }
      }
    }
  }

  return frag;
}

//********************************************************
//Pre: cert
//Post: Retorna el nombre total d’operacions de grua realitzades per la terminal
//Cost: Θ(1)
nat terminal::ops_grua() const noexcept{
    return _ops_grua;
}

//--------------------------------------------------------
//Copia a l el conjunt de matrícules dels contenidors en espera i les ordena.
//Pre: cert
//Post:Retorna el contingut actual de l’àrea d’espera.
//Cost: Θ(|_espera|*log |_espera|) (ordenació de la llista).
void terminal::area_espera(list<string> &l) const noexcept{
    l = _espera;
    l.sort();
}
//--------------------------------------------------------
//Pre: cert
//Post:Retorna el nombre de fileres del magatzem
//Cost: Θ(1)
nat terminal::num_fileres() const noexcept{
    return _n;
}
//--------------------------------------------------------
//Pre: cert
//Post: Retorna el nombre de places per filera del magatzem.
//Cost: Θ(1)
nat terminal::num_places() const noexcept{
    return _m;
}
//--------------------------------------------------------
//Aquest valor correspon a l’alçada màxima del magatzem, no a l’alçada ocupada actualment
//Pre: cert
//Post: Retorna el nombre màxim de pisos del magatzem.
//Cost: Θ(1)
nat terminal::num_pisos() const noexcept{
    return _h; 
}
//--------------------------------------------------------
//Pre: cert
//Post: Retorna l’estratègia d’emmagatzematge utilitzada per la terminal
//Cost: Θ(1)
terminal::estrategia terminal::quina_estrategia() const noexcept{
    return _stra;
}
//********************************************************



//###############**************** private methods ********************########


//Comprova si un contenidor de longitud len es pot col·locar a la filera i, pis k començant a la plaça j_b.
//Condicions :
//  El contenidor no surt dels límits de la filera (j_b + len <= _m).
//  Totes les places del j_b a j_b+len estan lliures al pis k.
//  Si k > 0, totes les places del tram estan suportades --> 
//    al pis inferior (k-1) hi ha contenidor a cada plaça corresponent.
//Pre: 0 <= i < _n .... 0 <= k < _h .... 0 <= j_b < _m .... len pertanyi a {1,2,3}
//Post: Retorna cert si el contenidor es pot col·locar a la posició indicada.
//Cost: Θ(len) ... com que len <= 3, és Θ(1).
bool terminal::_can_place(nat i, nat k, nat j_b, nat len) const noexcept {
  bool ok = true;
  if (j_b + len > _m) ok = false;
  // comprobar que el tramo está vacío
  nat j = j_b;
  while(ok and (j < j_b + len)) {
    if(_grid[i][k][j]._matricula != "") ok = false;
    else ++j;
  }
  // comprobar soporte si k>0
  if (ok and k > 0) {
    nat j = j_b;
    while (ok and (j < j_b + len)) {
      if (_grid[i][k - 1][j]._matricula == "") ok = false;
      else ++j;
    }
  }

  return ok;
}

//********************************************************
//Cerca una ubicació vàlida per a un contenidor de longitud len segons l’estratègia FIRST_FIT.
//La _grid s’explora en ordre lexicogràfic creixent: filera (i), plaça (j) i pis (k). 
//primera ubicació que compleix les condicions d’emmagatzematge --> és retornada mitjançant els paràmetres de sortida.
//Pre: len pertanyi a {1,2,3}
//Post:Si retorna cert --> (oi, oj_b, ok) indica la ubicació on es pot col·locar el contenidor
//     Si retorna fals --> no existeix cap ubicació vàlida al magatzem.
//Cost: Θ(_n*_m*_h)
bool terminal::_find_first_fit(nat len, nat &oi, nat &ok, nat &oj_b) const noexcept {
  bool found = false;

  nat i = 0;
  while (i < _n and !found) {
    nat j = 0;
    while (j + len <= _m and !found) {
      nat k = 0;
      while (k < _h and !found) {
        if (_can_place(i, k, j, len)) {
          oi = i;
          ok = k;
          oj_b = j;
          found = true;
        }
        ++k;
      }
      ++j;
    }
    ++i;
  }

  return found;
}

//********************************************************
//Cerca una ubicació vàlida per a un contenidor de longitud len segons l’estratègia LLIURE(best fit)
//Per a cada possible posició inicial (i, j0, k) que admeti col·locació (_can_place),
//es calcula la longitud total del tram lliure i suportat a partir de j0 (run).
//Es tria la ubicació que minimitza slack = run-len (minimitza espai sobrant),
//i en cas d’empat es desempata per ubicació més petita
//Pre: len pertanyi a {1,2,3}
//Post: cert --> (oi, oj_b, ok) indica la ubicació escollida (filera, plaça inicial i pis).
//      fals --> no existeix cap ubicació vàlida al magatzem segons aquest criteri.
//Cost:
//cas pitjor: Θ(_n*_h*_m*_m)
//cas mitjà (assumint una ocupació no patològica del magatzem): Θ(_n*_m*_h), ja que la longitud esperada del tram lliure és constant.
bool terminal::_find_lliure(nat len, nat &oi, nat &ok, nat &oj_b) const noexcept {
  bool found = false;
  nat best_slack = 0;
  
  //Recorregut exhaustiu de totes les ubicacions candidates (i, j0, k).
  //Només considerem j0 tals que el contenidor càpiga en la filera.
  for (nat i = 0; i < _n; ++i) {
    for (nat j0 = 0; j0 + len <= _m; ++j0) {
      for (nat k = 0; k < _h; ++k) {
        
        //Filtre de viabilitat: comprova que el contenidor es pot col·locar (i, j0, k)
        bool can = _can_place(i, k, j0, len);
        
        if (can) {
          
          //Mesura del forat disponible: calculem run, la longitud del tram consecutiu de places lliures i suportades
          nat run = 0;
          bool stop = false;
          
          while (j0 + run < _m and !stop) {
            nat j = j0 + run;
            
            if (_grid[i][k][j]._matricula != "") {
              stop = true;
            } else {
              if (k > 0 and _grid[i][k - 1][j]._matricula == "") {
                stop = true;
              } else {
                ++run;
              }
            }
          }
          
          //slack = espai sobrant del forat respecte len.
          //Es tria el slack mínim... cas d’empat --> ubicació lexicogràficament menor
          nat slack = run - len;
          
          if (!found) {
            found = true;
            best_slack = slack;
            oi = i;
            ok = k;
            oj_b = j0;
          } else {
            bool better = false;
            
            if (slack < best_slack) {
              better = true;
            } else {
              if (slack == best_slack) {
                if (i < oi) {
                  better = true;
                } else {
                  if (i == oi and j0 < oj_b) better = true;
                }
              }
            }
            
            //Actualització del millor candidat
            if (better) {
              best_slack = slack;
              oi = i;
              ok = k;
              oj_b = j0;
            }
          }
        }
      }
    }
  }

  return found;
}

//********************************************************
//Escriu la matrícula a les len places consecutives del pis k de la filera i,
//començant a la plaça j_b. Marca únicament la primera plaça del contenidor (j_b) amb el flag _left.
//Pre: La ubicació (i, k, j_b) és vàlida i compleix les condicions --> _can_place(i, k, j_b, len) és cert
//Post: Les cel·les j_b a j_b+len del pis k i filera i queden ocupades pel mat.
//Cost: Θ(len) ... len <= 3 --> Θ(1)
void terminal::_place(const string &mat, nat i, nat k, nat j_b, nat len) {
  for (nat j = j_b; j < j_b + len; ++j) {
    _grid[i][k][j]._matricula = mat;
    _grid[i][k][j]._left = (j == j_b);
  }
}

//********************************************************
//Pre: _espera conté matrícules existents al catàleg _cat amb posició <-1,0,0>.
//Post: Es poden haver mogut 0 o més contenidors de _espera al magatzem.
//Cost (pitjor cas):
//W = |_espera| ... Cada intent d’inserció --> una cerca FIRST_FIT de cost Θ(_n*_m*_h) 
//En el pitjor cas es poden provar Θ(W) contenidors en diverses iteracions --> Θ(W*_n*_m*_h)
void terminal::_reinsert_waiting_first_fit() {
  bool moved = true;

  while (moved) {
    moved = false;

    bool inserted = false;
    list<string>::iterator it = _espera.end();

    while (it != _espera.begin() and !inserted) {
      list<string>::iterator prev = it;
      --prev;
      
      const string mat = *prev;
      
      info_cont inf = _cat[mat];
      const nat L = inf._len / 10;
      
      nat i, k, j0;
      bool ok = _find_first_fit(L, i, k, j0);
      
      if (ok) {
        _place(mat, i, k, j0, L);
        inf._pos = ubicacio((int)i, (int)j0, (int)k);
        _cat.assig(mat, inf);
        
        _espera.erase(prev);
        ++_ops_grua;
        moved = true;
        inserted = true;      
      } else {
        //seguir hacia atrás
        it = prev;
      }
    }
  }
}

//********************************************************
//Pre: _espera conté matrícules de contenidors existents al catàleg _cat amb posició <-1,0,0>
//Post: Es poden haver mogut 0 o més contenidors de _espera al magatzem.
//      Els contenidors que no poden ser reubicats romanen a l’àrea d’espera.
//Cost (pitjor cas):
//W = |_espera| ... Cada intent d’inserció crida _find_lliure, amb cost Θ(_n*_h*_m*_m)
//pitjor cas --> intentar Θ(W) insercions --> cost total Θ(W*_n*_h*_m*_m).
void terminal::_reinsert_waiting_lliure() {
  bool moved = true;
  while (moved) {
    moved = false;
    
    bool inserted = false;
    list<string>::iterator it = _espera.end();
    while (it != _espera.begin() and !inserted) {
      list<string>::iterator prev = it;
      --prev;
      
      const string mat = *prev;
      
      info_cont inf = _cat[mat];
      const nat L = inf._len / 10;
      
      nat i, k, j0;
      bool ok = _find_lliure(L, i, k, j0);
      
      if (ok) {
        _place(mat, i, k, j0, L);
        inf._pos = ubicacio((int)i, (int)j0, (int)k);
        _cat.assig(mat, inf);
        
        _espera.erase(prev);
        ++_ops_grua;
        
        moved = true;
        inserted = true;      
      } else {
        //seguir hacia atrás
        it = prev;
      }
    }
  }
}

//********************************************************
//Pre: La ubicació (i, k, j_b) correspon a un contenidor existent al magatzem.
//     len pertanyi a {1,2,3}
//Post: Les cell j_b a j_b+len del pis k i filera i queden lliures.
//Cost: Θ(len) ... len <= 3 --> Θ(1).
void terminal::_clear(nat i, nat k, nat j_b, nat len) noexcept {
  for (nat j = j_b; j < j_b + len; ++j) {
    _grid[i][k][j]._matricula.clear();
    _grid[i][k][j]._left = false;
  }
}

//********************************************************
//Pre: a0 <= a1 ... b0 <= b1.
//Post: Retorna cert si els intervals tenen almenys una posició comuna.
//Cost: Θ(1)
bool terminal::_intersecta(nat a0, nat a1, nat b0, nat b1) const noexcept {
  return !(a1 <= b0 or b1 <= a0);
}

//********************************************************
//Pre: a apunta a un array de n cadenes vàlid...n >= 0
//Post: Retorna cert si existeix algun índex i tal que a[i] == x
//Cost: Θ(n)
bool terminal::array_contains(const string* a, nat n, const string& x) {
  bool found = false;
  for (nat i = 0; i < n; ++i) {
    if (!found and a[i] == x) found = true;
  }
  return found;
}

//********************************************************
//Pre: cert
//Post: La memòria dinàmica associada a _grid ha estat alliberada --> _grid == nullptr.
//Cost: Θ(_n*_h) --> s’alliberen _n*_h arrays de mida _m, però delete[] és Θ(1) respecte la mida de l’array.
void terminal::_free_grid() noexcept {
  
  if (_grid != nullptr) {
    for (nat i = 0; i < _n; ++i) {
      for (nat k = 0; k < _h; ++k) {
        delete[] _grid[i][k];
      }
      delete[] _grid[i];
    }
    delete[] _grid;
    _grid = nullptr;
  }
}

//********************************************************
//Pre: n > 0... h > 0 ... m > 0 ........ _grid == nullptr
//Post: _grid apunta a una graella vàlida de dimensions n*h*m.
//      totes les cells estan inicialitzades
//Cost: Θ(n*h*m)
void terminal::_alloc_grid(nat n, nat h, nat m) {
  _grid = new cell**[n];
  for (nat i = 0; i < n; ++i) {
    _grid[i] = new cell*[h];
    for (nat k = 0; k < h; ++k) {
      _grid[i][k] = new cell[m];
      // inicialitzat amb matricula="" i left=false
    }
  }
}



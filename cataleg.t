//private

//Pre: cert
//Post: Retorna el valor de dispersio de la clau k calculat mitjançant 
//	l'algoritme de Horner. Es produeix l'error "ClauStringBuit" si la clau es buida.
//Cost: Θ(n)... n == la mida de k
template <typename Valor>
long cataleg<Valor>::h(const string &k) const{
    if(k.empty()) throw error(ClauStringBuit);
    unsigned long n = 0;
    for(nat i = 0; i < k.length(); ++i) {
        n = n * 31 + k[i];
    }
    return (long)n;
}

//..................................................
//Pre: cert
//Post: Redimensiona la taula de dispersió amb una mida el doble que l’anterior més un (_M --> 2*_M+1)
//Cost: Θ(n) ... n == _M + _quants
template <typename Valor>
void cataleg<Valor>::redispersio() {
    nat nova_M = 2 * _M + 1;

    node_hash **nova_taula = new node_hash*[nova_M];
    for (nat i = 0; i < nova_M; ++i) nova_taula[i] = nullptr;

    // Reubicar nodos REUSANDO memoria y manteniendo ORDEN por _k en cada cubeta
    for (nat i = 0; i < _M; ++i) {
        node_hash* curr = _taula[i];
        while (curr != nullptr) {
            node_hash* seg = curr->_seg;   // guardar siguiente (curr será movido)
            nat pos = h(curr->_k) % nova_M;
            
            // insertar curr en nova_taula[pos] manteniendo orden ascendente por clave
            node_hash* inter = nova_taula[pos];
            node_hash* prev = nullptr;

            while (inter != nullptr and inter->_k < curr->_k) {
                prev = inter;
                inter = inter->_seg;
            }

            if (prev == nullptr) {
                curr->_seg = nova_taula[pos];
                nova_taula[pos] = curr;
            } else {
                prev->_seg = curr;
                curr->_seg = inter;
            }

            curr = seg;
        }

        _taula[i] = nullptr; // deja claro que ya no hay nodos aquí
    }

    delete[] _taula;
    _taula = nova_taula;
    _M = nova_M;
    // _quants no canvia
}

//------------------------------------------------------------------
//Pre: cert
//Post: Allibera la memoria dinamica ocupada pel node p.i tots els nodes accessibles mitjancant el punter _seg.
//Cost: Θ(n), on n es el nombre de nodes de la llista que comenca a p
template <typename Valor>
void cataleg<Valor>::esborra_nodes(node_hash *p){
    node_hash* curr = p;
    while (curr != nullptr) {
    	node_hash* nxt = curr->_seg;
    	delete curr;
    	curr = nxt;
    }
}

//------------------------------------------------------------------
// public

//Pre: cert
//Post: Constructora. Crea un catàleg buit on numelems és el nombre
//	aproximat d’elements que com a màxim s’inseriran al catàleg. Si 
//	numelems es 0, es crea amb mida 11, en cas contrari la mida de la taula es numelems*2+1.
//Cost: Θ(n) ...  n == _M
template <typename Valor>
cataleg<Valor>::cataleg(nat numelems){
    if (numelems == 0)
        _M = 11;
    else
        _M = numelems*2+1;

    _taula = new node_hash*[_M];
    for(nat i = 0; i < _M ; ++i){
        _taula[i] = nullptr;
    }
    _quants = 0;
}

//------------------------------------------------------------------
//Pre: cert
//Post: Constructora per copia. Crea un objecte de tipus cataleg igual a c
//Cost: Θ(n) ... n ==  _M + _quants
template <typename Valor>
cataleg<Valor>::cataleg(const cataleg& c){
    _quants = c._quants;
    _M = c._M;
    _taula = new node_hash*[_M];

    for (nat i = 0; i < _M; ++i) {
        _taula[i] = nullptr;
        node_hash* src = c._taula[i];
        node_hash** dst = &_taula[i];

        while (src != nullptr) {
            *dst = new node_hash{src->_k, src->_v, nullptr};
            dst = &((*dst)->_seg);
            src = src->_seg;
        }
    }
}

//------------------------------------------------------------------
//Pre: cert
//Post: Operador d'assignacio. Si c es un objecte diferent al p.i.,
// 	s'allibera la memoria actual i es copien els atributs i tots els 
// 	nodes de c. retorna una referencia al p.i.
//Cost: Θ(n) ... n == _M_pi + _M_c + _quants_c ... on _M_pi es la 
// 	mida original, i _M_c i _quants_c son la mida i elements del cataleg a copiar.
template <typename Valor>
cataleg<Valor>& cataleg<Valor>::operator=(const cataleg<Valor>& c){
    
    if (this != &c){
	    for (nat i = 0; i < _M; ++i) {
		    esborra_nodes(_taula[i]);
	    }
	    delete[] _taula;
	    
	    _M = c._M;
	    _quants = c._quants;
	    _taula = new node_hash*[_M];

	    for(nat i = 0; i < _M; ++i){
            _taula[i] = nullptr;
            node_hash* curr = c._taula[i];
            node_hash* last = nullptr;

            while (curr) {
                node_hash* n = new node_hash{curr->_k, curr->_v, nullptr};
                if (last == nullptr) {
                    _taula[i] = n;
                } else {
                    last->_seg = n;
                }
                last = n;
                curr = curr->_seg;
            }
	    }
    }
    return *this;   
}

//------------------------------------------------------------------
//Pre: cert
//Post: Destructora. S'allibera la memoria dinamica ocupada pels 
// 	nodes de totes les llistes de la taula i l'array de punters en si.
//Cost: Θ(n) ... n == _M + _quants
template <typename Valor>
cataleg<Valor>::~cataleg() noexcept{
    for(nat i = 0; i < _M; ++i){
        esborra_nodes(_taula[i]);
    }
    delete[] _taula;
}

//------------------------------------------------------------------
//Pre: cert
//Post: Mètode modificador. Insereix el parell <k, v> indicat.
//	En cas que la clau k ja existeixi en el catàleg actualitza el valor
// 	associat. Genera un error amb codi ClauStringBuit en cas que la clau sigui l’string buit.
//Cost: Mitja Θ(1) (si no hi ha redispersio), Pitjor Θ(n) on n = _M + _quants (si hi ha redispersio o moltes colisions).
template <typename Valor>
void cataleg<Valor>::assig(const string &k, const Valor &v){ 
    if(k.empty()) throw error(ClauStringBuit);

    if((double(_quants)/_M) >= 0.75){ // redispersió
        redispersio();
    }
    
    nat index = h(k) % _M;
    node_hash* n = _taula[index];
    node_hash* nant = nullptr;
    
    while((n != nullptr) and (n->_k < k)){
        nant = n;
        n = n->_seg;
    }
    
    if (n != nullptr and n->_k == k) {
    	n->_v = v; // update existing
    } else{
        node_hash* nou = new node_hash{k, v, n};
        if(nant == nullptr){
            _taula[index] = nou;
        } else{
            nant->_seg = nou;
        }
        ++_quants;
    }
}

//------------------------------------------------------------------
//Pre: cert
//Post: Elimina del catàleg el parell que té com a clau k. En cas que 
// 	la clau k no existeixi en el catàleg genera l'error "ClauInexistent".
// 	Si la clau k es buida, genera l'error "ClauStringBuit"
//Cost: Mitja Θ(1), Pitjor Θ(n) on n es el nombre de nodes a la llista de colissio.
template <typename Valor>
void cataleg<Valor>::elimina(const string &k){
    if(k.empty()) throw error(ClauStringBuit);
    
    nat po = h(k) % _M;
    node_hash *curr = _taula[po];
    node_hash *prev = nullptr;
    
    if(_taula[po] == nullptr) throw error(ClauInexistent);
    
    while((curr != nullptr) and curr->_k < k){
	    prev = curr;
	    curr = curr->_seg;
    }
    if (curr == nullptr or curr->_k != k) throw error(ClauInexistent);
    
    
    if (prev == nullptr) {
        // caso 1: curr es la cabeza de la lista
        _taula[po] = curr->_seg;
    } else {
        // caso 2: nodo en medio o final
        prev->_seg = curr->_seg;
    }
    
    delete curr;
    
    --_quants;
}

//------------------------------------------------------------------
//Pre: cert
//Post: Retorna true si i només si la clau k existeix dins del catàleg; false en cas contrari.
//Cost: Mitja Θ(1), Pitjor Θ(n) on n es el nombre de nodes a la llista de colissio.
template <typename Valor>
bool cataleg<Valor>::existeix(const string &k) const noexcept{
    bool found = false;
    
    if (!k.empty()) {
        nat po = h(k) % _M;
        node_hash* curr = _taula[po];
        while (curr != nullptr and curr->_k < k) {
            curr = curr->_seg;
        }
        found = (curr != nullptr and curr->_k == k);
    }
    
    return found;
}

//------------------------------------------------------------------
//Pre: cert
//Post: Retorna el valor associat a la clau k; si no existeix cap parell amb
// 	clau k llavors genera un error amb codi ClauInexistent. Si la clau k es buida, genera l'error ClauStringBuit
//Cost: Mitja Θ(1), Pitjor Θ(n) on n es el nombre de nodes a la llista de colissio.
template <typename Valor>
Valor cataleg<Valor>::operator[](const string &k) const{
    if(k.empty()) throw error(ClauStringBuit);
    nat po = h(k) % _M;
    node_hash *curr = _taula[po];
    
    while((curr != nullptr) and curr->_k < k){
        curr = curr->_seg;
    }
    if(curr == nullptr or curr->_k != k){
    	throw error(ClauInexistent);
    }
    return curr->_v;
}

//------------------------------------------------------------------
//Pre: cert
//Post: Retorna el nombre d'elements guardats actualment al cataleg (_quants)
//Cost: Θ(1)
template <typename Valor>
nat cataleg<Valor>::quants() const noexcept{
    return _quants;
}



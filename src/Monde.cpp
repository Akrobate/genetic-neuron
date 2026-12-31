#include "../include/Monde.h"

Monde::Monde() {
    //ctor
    this->sizeX = 1000;
    this->sizeY = 1000;
    this->stepXY = 20;
    this->generation = 0;
    this->nbSensorInputs = 6;
    this->filepath = "data/";
}

void Monde::setSensorInputs(int nbSensorInputs) {
    if (nbSensorInputs < 1)
        nbSensorInputs = 1;
    this->nbSensorInputs = nbSensorInputs;
}

void Monde::clearEat() {
    // individus clear scores
    for (int i = 0; i < this->individus.size(); i++) {
        this->individus[i].eaten = 0;
    }
}


void Monde::checkEat() {
    //penser a implementer le compteur de bouffe
    for (int i =0; i < this->individus.size(); i++) {
        for (int j = 0; j < this->items.size(); j++) {
            double dist = this->calculDistance(&this->individus[i], &this->items[j]);
            if (dist < this->items[j].size) {
                this->items.erase(this->items.begin() + j);
                this->individus[i].eat();
            }
        }
    }
}


void Monde::respawnItems() {
    int actualsize = this->items.size();
    if (actualsize < this->nbItems) {
        Item item;
        item.positionAleatoire( this->sizeX / 2 , this->sizeY/2, -this->sizeX / 2);
        this->items.push_back(item);
    }
}


double Monde::calculDistance(Individus * individus, Item * item) {
    double x;
    double y;
    double dist;
    x = individus->x - item->x;
    y = individus->y - item->y;
    dist = sqrt((x*x) + (y*y));
    return dist;
}

void Monde::createIndividus(int nbr) {
    this->nbIndividus = nbr;
    for (int i=0; i<nbr; i++) {
        Individus ind(this->nbSensorInputs);
        this->individus.push_back(ind);
    }
}

void Monde::createItems(int nbr) {
    this->nbItems = nbr;
    for (int i=0; i<nbr; i++) {
        Item item;
        item.positionAleatoire( this->sizeX / 2 , this->sizeY/2, -this->sizeX / 2);
        this->items.push_back(item);
    }
}


void Monde::saveIndividus(string filename) {

    string path = this->filepath;
    string filenamePath = path+filename;
    char *nomFichier = const_cast<char*>(filenamePath.c_str());

    ofstream fichier(nomFichier, ios::out | ios::trunc);
    if (fichier) {
        // On ecrit le numero de la generation
        fichier << "GENERATION: " << this->generation << endl;

        // On ecrit le nombre d'individus
        fichier << "INDIVIDUS: " << this->individus.size() << endl;
        fichier << "SENSOR_INPUTS: " << this->nbSensorInputs << endl;

        // On ecrit le nombre d'items dans le monde
        fichier << "ITEMS: " << this->items.size() << endl;

        // On calcule puis on ecrit le score total des individus
        int scoreTotal = 0;
        for (int i = 0; i < this->individus.size(); i++) {
            scoreTotal += this->individus[i].eaten;
        }
        fichier << "SCORETOTAL: " << scoreTotal << endl;

        // on ecrit les scores de chaqu'un des individus
        fichier << "[INDIVIDUS_SCORES]" << endl;
        for (int i = 0; i < this->individus.size(); i++) {
            fichier << this->individus[i].eaten << ' ';
        }
        fichier << endl;
        fichier << "[/INDIVIDUS_SCORES]" << endl;

        // on ecrit chaque individus
        fichier << "[INDIVIDUS]" << endl;
        for (int i = 0; i < this->individus.size(); i++) {
            vector<int> poids = this->individus[i].brain.exportVectorPoids();
            for (int j = 0; j < (int)poids.size(); j++) {
                fichier << poids[j] << ' ';
            }
            fichier << endl;
        }
        fichier << "[/INDIVIDUS]" << endl;
        fichier << "FILEEND" << endl;
        fichier.close();
    }
}


bool Monde::loadLastGeneration(string generationName) {

    string filetotest = this->filepath + generationName + "-";
    string filetoload;
    bool next = true;
    int generation = 0;
    ostringstream oss;

    while (next) {
        generation++;

        ostringstream oss;
        oss << generation;
        string filetotest2 = filetotest + oss.str() + ".txt";

        cout << filetotest2 << endl;

        char *nomFichier = const_cast<char*>(filetotest2.c_str());
        FILE* fp = NULL;

        fp = fopen( nomFichier, "rb" );
        if( fp != NULL ) {
            fclose( fp );
            filetoload = generationName + "-" + oss.str() + ".txt";
        } else {
            next = false;
        }
    }

    cout << "Fichier sera charge:" << filetoload << endl;

    if (filetoload.empty())
        return false;

    ifstream fichier((this->filepath + filetoload).c_str(), ios::in);
    if (!fichier)
        return false;

    int expectedWeights = (this->nbSensorInputs + 1) * 2;
    int fileSensorInputs = -1;
    string token;
    while (fichier >> token) {
        if (token == "SENSOR_INPUTS:") {
            fichier >> fileSensorInputs;
        }
        if (token == "[INDIVIDUS]") {
            int weightCount = 0;
            while (fichier >> token && token != "[/INDIVIDUS]")
                weightCount++;
            if (fileSensorInputs >= 0 && fileSensorInputs != this->nbSensorInputs)
                return false;
            if (weightCount < expectedWeights || weightCount % expectedWeights != 0)
                return false;
            this->loadIndividus(filetoload);
            return true;
        }
    }
    return false;
}


void Monde::loadIndividus(string filename) {

    string path = this->filepath;
    string filenamePath = path+filename;

    // On réinitialise le monde
    this->individus.clear();
    this->items.clear();
    this->nbIndividus = 0;
    this->nbItems = 0;

    char *nomFichier = const_cast<char*>(filenamePath.c_str());

    ifstream fichier(nomFichier, ios::in);
    if (fichier) {
        string usefull;

          while(!fichier.eof()) {
                fichier >> usefull;

                // On set le numero de la generation
                if (usefull.compare("GENERATION:") == 0) {
                    int nbGenerations;
                    fichier >> nbGenerations;
                    this->generation = nbGenerations;
                }

                // Creation du bon nombre d'Items
                if (usefull.compare("ITEMS:") == 0) {
                    int nbItems;
                    fichier >> nbItems;
                    this->createItems(nbItems);
                }

                // Creation et chargement d'individus
                if (usefull.compare("[INDIVIDUS]") == 0) {

                    fichier >> usefull;
                    while (usefull.compare("[/INDIVIDUS]") != 0) {
                        Individus ind(this->nbSensorInputs);
                        vector<int> poids;
                        int nPoids = (int)ind.brain.exportVectorPoids().size();
                        poids.push_back(atoi(usefull.c_str()));
                        for (int i = 1; i < nPoids; i++) {
                            int weight = 0;
                            fichier >> weight;
                            poids.push_back(weight);
                        }
                        ind.brain.importVectorPoids(poids);
                        this->individus.push_back(ind);
                        this->nbIndividus = this->individus.size();
                        fichier >> usefull;
                    }

                }

            }
       fichier.close();
    }
}


void Monde::step() {
    for(int i=0; i < this->individus.size(); i++) {
        this->individus[i].moove();
        this->individus[i].updateFrontalSensor(this->items);
    }
    this->checkEat();
    this->respawnItems();
}


void Monde::draw() {
    this->drawTerrain();

    for(int i=0; i < this->individus.size(); i++) {
        this->individus[i].draw();
    }

    for(int i=0; i < this->items.size(); i++) {
        this->items[i].draw();
    }
}


void Monde::drawTerrain() {

    glPushMatrix();
    glTranslated(- this->sizeX / 2, - this->sizeY / 2 , 0);
    glBegin(GL_LINES);
    glColor3ub(100,0,0);

    for (int x=0; x <= this->sizeX; x = x + this->stepXY) {
        glVertex3d(x,0,0);
        glVertex3d(x,this->sizeY,0);
    }

    for (int y=0; y <= this->sizeY; y = y + this->stepXY) {
        glVertex3d(0,y,0);
        glVertex3d(this->sizeX, y,0);
    }

    glEnd();
    glPopMatrix();
}

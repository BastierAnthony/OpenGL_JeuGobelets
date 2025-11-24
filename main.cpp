#include <iostream>
#include <stdio.h>
#include <array>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include "glm/glm.hpp"
#include <vector>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "pointlight.h"
#include "loadobj.h"
#include "mesh.h"
#include "userinterface.h"

struct InstanceObjet {
    int numero;
    Mesh mesh;
    float t = 1.0f;
    glm::vec3 pos;      // position actuelle
    glm::vec3 depart;
    glm::vec3 cible;   // position cible
    glm::vec3 intermediaire;
};
enum class Etat {Arrêté, Mélange, AttendInput, AfficheRésultat, Terminé};
Etat jeu = Etat::Arrêté;


// Mouvement en courbes de Béziers
glm::vec3 p0, p1, p2;
glm::vec3 bezier2(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, float t) {
    return (1 - t) * (1 - t) * p0
           + 2 * (1 - t) * t * p1
           + t * t * p2;
}


using namespace std;

int main()
{
    string path = "../..";
/////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }


    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core


/////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width=600;
    int height=600;

    //On récupère les dimensions de l'écran pour créer la fenètre
    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);

    //Enfin on crée la fenêtre
    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    //On vérifie que l'initialisation a bien marché
    if (window==NULL){
        fprintf(stderr, "Erreur lors de la création de la fénêtre\n");
        glfwTerminate();
        return -1;
    }

    //Enfin on définit la fenêtre créée comme la fenêtre sur laquelle on va dessiner
    glfwMakeContextCurrent(window);



/////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialisation de GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Erreur lors de l'initialisation de GLEW\n");
        return -1;
    }

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
/////////////////////////On crée un Renderer/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Renderer renderer;


/////////////////////////On crée un Shader/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/shaders/SimpleVertexShader.vertexshader", path+"/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();

/////////////////////////On crée la camera et les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera cam(width, height);
    NavigationControls controls(window, &cam);

/////////////////////////On ajoute la lumière//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    glm::vec3 ambientLightColor = glm::vec3(1.0f, 1.0f, 1.0f);

    shader.setUniform3fv("ambientLight", ambientLightColor);

    PointLight pl;
    pl.setColor(glm::vec3(1.0f, 0.0f, 0.0f));
    pl.setPosition(glm::vec3(0.0f, 0.5f, 0.0f));


    float g_speed = 2.0f;
    float g_arcHeight = 0.12f;

/////////////////////////On ajoute l'interface utilisateur//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    UserInterface ui(&pl, &g_speed, &g_arcHeight, nullptr, window);

/////////////////////////Création des formes à afficher/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



    // --- Création du sol ---
    Mesh ground;
    {
        float groundSize = 1.0f;
        float groundY = 0.1f;
        std::vector<glm::vec3> groundVerts = {
            {-groundSize, groundY, -groundSize},
            {-groundSize, groundY,  groundSize},
            { groundSize, groundY,  groundSize},
            {-groundSize, groundY, -groundSize},
            { groundSize, groundY,  groundSize},
            { groundSize, groundY, -groundSize}
        };
        std::vector<glm::vec2> groundUVs  = {
            {0.0f, 0.0f},
            {0.0f, 1.0f},
            {1.0f, 1.0f},
            {0.0f, 0.0f},
            {1.0f, 1.0f},
            {1.0f, 0.0f}
        };
        std::vector<glm::vec3> groundNormals(6, glm::vec3(0.0f, 1.0f, 0.0f));

        createMeshFromData(ground, groundVerts, groundUVs, groundNormals);
        //ground.color = glm::vec3(0.25f, 0.6f, 0.25f);
        ground.texture = new Texture(path + "/textures/marbre.png");
        ground.hasTexture = true;
        ground.model = glm::mat4(1.0f);
    }

    // --- Chargement des gobelets ---
    Mesh cup;
    {
        std::vector<glm::vec3> vertices;
        std::vector<glm::vec2> uvs;
        std::vector<glm::vec3> normals;
        bool res = loadOBJ(path + "/objects/cup.obj", vertices, uvs, normals);
        if (!res || vertices.empty()) {
            fprintf(stderr, "Erreur lors du chargement du fichier OBJ\n");
        } else {
            createMeshFromData(cup, vertices, uvs, normals);
            cup.color = glm::vec3(0.8f, 0.7f, 0.6f); // couleur fallback
            cup.hasTexture = false;
            cup.texture = nullptr;

            cup.texture = new Texture(path + "/textures/eau.jpg");
            cup.hasTexture = true;

        }
    }


    // --- Chargement de la balle ---
    Mesh ball;
    {
        std::vector<glm::vec3> verticesBall;
        std::vector<glm::vec2> uvsBall;
        std::vector<glm::vec3> normalsBall;
        bool res = loadOBJ(path + "/objects/sphere.obj", verticesBall, uvsBall, normalsBall);
        if (!res || verticesBall.empty()) {
            fprintf(stderr, "Erreur lors du chargement du fichier OBJ\n");
        } else {
            createMeshFromData(ball, verticesBall, uvsBall, normalsBall);
            ball.color = glm::vec3(0.8f, 0.7f, 0.6f); // couleur fallback
            ball.hasTexture = false;
            ball.texture = nullptr;

            ball.texture = new Texture(path + "/textures/texture.jpg");
            ball.hasTexture = true;

        }
    }


    // ---- Positionnement initial ----
    float x = 0.0f;
    float y = 0.2f;
    float z = 0.2f;
    glm::vec3 pos_1(x+0.3f, y, z);
    glm::vec3 pos_2(x, y, z);
    glm::vec3 pos_3(x-0.3f, y, z);

    InstanceObjet gobelets[3];
    std::array<glm::vec3, 3> randDisp;

    gobelets[0].numero = 0;
    gobelets[1].numero = 1;
    gobelets[2].numero = 2;

    gobelets[0].mesh = cup;
    gobelets[1].mesh = cup;
    gobelets[2].mesh = cup;

    gobelets[0].pos = pos_1;
    gobelets[1].pos = glm::vec3(x, y+0.1f, z);;
    gobelets[2].pos = pos_3;

    gobelets[0].cible = pos_1; // Au démarrage, position cible = position initiale
    gobelets[1].cible = pos_2; // Sauf pour le gobelet dans lequel va se trouver la balle
    gobelets[2].cible = pos_3;


    InstanceObjet balle;
    balle.mesh = ball;
    glm::vec3 pos_balle(x, y-0.04f,z);
    balle.pos = pos_balle;
    balle.cible = pos_balle;


    // --- Activation du depth test, cull face---
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);


/////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Assure que l'on peut capturer les touche de clavier
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    //On autorise les tests de profondeur
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);


    float timer = 0.0f;
    float dureeMelange = 3.0f/g_speed;
    int nbMelange = 0;
    int nbMaxMelange = 10;
    int choixGobelet = -1;
    int posBalle = 1;
    float dureeRevelation = 3.0f;
    float timerRevelation = 0.0f;
    float timerFinJeu = 0.0f;
    float dureeAvantFermeture = 4.0f;
    float lastTime = glfwGetTime();
    float currentTime, deltaTime;

    glm::vec3 modelPosition(0.0f, 0.0f, 0.0f);
    glm::vec3 modelScale(0.01f, 0.01f, 0.01f);

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        ImGuiIO& io = ImGui::GetIO();
        if (!io.WantCaptureMouse) {
            controls.update(deltaTime, &shader);
        }
        cam.computeMatrices(width, height);
        shader.Bind();
        shader.setUniform3fv("cameraPos", cam.position);
        shader.setUniform1i("usePointLight", 0);



        ////////////////Lumière de résultat///////////////
        if (jeu == Etat::AfficheRésultat) {
            pl.setPosition(gobelets[choixGobelet].pos + glm::vec3(0.0f, 0.5f, 0.0f));
            shader.setUniform1i("usePointLight", 1);
            shader.setUniform3fv("pointLightPos", pl.getPosition());
            shader.setUniform3fv("pointLightColor", pl.getColor());
        }

        ////////////////On commence par vider les buffers///////////////
        renderer.Clear();

        // ---- Dessin du sol ----
        drawMesh(ground, shader, cam);

        // ---- Dessin des gobelets ----
        std::array<std::array<glm::vec3, 3>, 6> dispositions = {{
            {pos_1, pos_2, pos_3},
            {pos_1, pos_3, pos_2},
            {pos_2, pos_3, pos_1},
            {pos_2, pos_1, pos_3},
            {pos_3, pos_2, pos_1},
            {pos_3, pos_1, pos_2}
        }};

        if (jeu == Etat::Arrêté) {
            gobelets[1].depart = gobelets[1].pos;
            gobelets[1].cible = pos_2;
            gobelets[1].intermediaire = 0.5f * (gobelets[1].depart + gobelets[1].cible) + glm::vec3(0.0f, g_arcHeight, 0.0f);
            gobelets[1].t = 0.0f;
            jeu = Etat::Mélange;
        }

        for (int i = 0; i < 3; i++) {

            glm::mat4 model =
                glm::translate(glm::mat4(1.0f), gobelets[i].pos) *
                glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(1,0,0)) *
                glm::scale(glm::mat4(1.0f), glm::vec3(0.01f));

            gobelets[i].mesh.model = model;
            drawMesh(gobelets[i].mesh, shader, cam);
        }


        // ---- Dessin de la balle ----
        glm::mat4 ballModel = glm::translate(glm::mat4(1.0f), balle.pos) * glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(1.0f, 0.0f, 0.0f)) * glm::scale(glm::mat4(1.0f), glm::vec3(0.005f));
        balle.mesh.model = ballModel;
        drawMesh(balle.mesh, shader, cam);

        // ---- Ajout UI ----
        ui.Bind(&shader);
        ui.Draw();

        ////////////////Partie rafraichissement de l'image et des évènements///////////////
        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();


        // ---- Animation gobelets ----
        timer += deltaTime;

        if (timer > dureeMelange && jeu == Etat::Mélange) {
            if (nbMelange >= nbMaxMelange){
                // On passe au prochain état
                ui.Addlog("Sous quel gobelet se trouve la balle ? Appuyez sur la touche 1, 2 ou 3.");
                jeu = Etat::AttendInput;
            } else {
                timer = 0;
                nbMelange +=1;

                int randnum = rand()%(6);
                randDisp = dispositions[randnum];

                for (int i = 0; i < 3; i++){
                    gobelets[i].depart = gobelets[i].pos;
                    gobelets[i].cible = randDisp[i];
                    gobelets[i].intermediaire = 0.5f * (gobelets[i].depart + gobelets[i].cible) + glm::vec3(0.0f, g_arcHeight, 0.0f);
                    gobelets[i].t = 0.0f;
                }
                balle.depart = balle.pos;
                balle.cible = glm::vec3(randDisp[1].x, randDisp[1].y - 0.04f, randDisp[1].z);
                balle.intermediaire = 0.5f * (balle.depart + balle.cible) + glm::vec3(0.0f, g_arcHeight, 0.0f);
                balle.t = 0.0f;


                for (int i = 0; i < 3; i++) {
                    if (glm::distance(randDisp[i].x, balle.pos.x) < 0.001f) {
                        posBalle = i;
                    }
                }
            }
        }

        for (int i = 0; i < 3; i++){
            gobelets[i].t = glm::clamp(gobelets[i].t + deltaTime * g_speed, 0.0f, 1.0f);
            gobelets[i].pos = bezier2(gobelets[i].depart, gobelets[i].intermediaire, gobelets[i].cible, gobelets[i].t);
        }
        balle.t = glm::clamp(balle.t + deltaTime * g_speed, 0.0f, 1.0f);
        balle.pos = bezier2(balle.depart, balle.intermediaire, balle.cible, balle.t);

        // ----- Choix du gobelet -----
        if (jeu == Etat::AttendInput) {
            if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
                choixGobelet = 0;
            else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
                choixGobelet = 1;
            else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
                choixGobelet = 2;
            if (choixGobelet != -1) {
                ui.Addlog("Vous avez choisi le gobelet n°"+std::to_string(choixGobelet+1));
                jeu = Etat::AfficheRésultat;
            }
        }

        // ----- Affichage du résultat -----
        if (jeu == Etat::AfficheRésultat) {
            timerRevelation += deltaTime;
            string resultat = "perdu :(";
            float t = glm::clamp(timerRevelation / dureeRevelation, 0.0f, 1.0f);
            float s = t*t*(3.0f - 2.0f*t);

            for (int i = 0; i < 3; ++i) {
                glm::vec3 posLevee(gobelets[i].pos.x, gobelets[i].pos.y + 0.1f, gobelets[i].pos.z);
                gobelets[i].pos= glm::mix(gobelets[i].pos, posLevee, s);
            }

            if (choixGobelet == posBalle) {
                pl.setColor(glm::vec3(0.0f, 1.0f, 0.0f));
                resultat = "gagné !";
            } else {
                pl.setColor(glm::vec3(1.0f, 0.0f, 0.0f));
            }
            if (t >= 1.0f) {
                ui.Addlog("La balle était cachée sous le gobelet "+std::to_string(posBalle+1));
                ui.Addlog("Vous avez "+resultat);
                // fin animation
                jeu = Etat::Terminé;
                timerFinJeu = 0.0f;
                shader.Bind();
            }
        }
        // ----- Fermeture du jeu -----
        if (jeu == Etat::Terminé) {
            timerFinJeu += deltaTime;

            if (timerFinJeu >= dureeAvantFermeture) {
                glfwSetWindowShouldClose(window, GL_TRUE);
            }
        }

    }

    // Clean up
    ball.destroy();
    ground.destroy();
    cup.destroy();

    // Swap buffers et events
    glfwSwapBuffers(window);
    glfwPollEvents();

    glfwTerminate();

    return 0;
}

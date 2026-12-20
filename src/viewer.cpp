/*
viewer.cpp
Autore: Daniele Musolino

Finestra grafica OpenGL/GLFW per la visualizzazione 3D della superficie z = f(x, y),
della traiettoria animata della discesa del gradiente e dei punti di partenza e arrivo.
*/

#include "viewer.h"

#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {

// Coordinate usate per disegnare la scena
const double sceneMin = -1.0;
const double sceneMax = 1.0;
const double sceneZMin = -0.7;
const double sceneZMax = 0.7;
const double axisEnd = 1.1;
const double axisLabelNear = 1.16;
const double axisLabelMiddle = 1.21;
const double axisLabelFar = 1.26;
const double axisLabelTop = -0.62;
const double axisLabelCenter = -0.70;
const double axisLabelBottom = -0.78;
const double zAxisEnd = 0.85;
const double zLabelLeft = -1.05;
const double zLabelRight = -0.95;
const double zLabelTop = 1.03;
const double zLabelBottom = 0.91;
const double zOffset = 0.035;

// Limiti e intervalli della scala colori
const double colorMin = 0.0;
const double colorMax = 1.0;
const double colorBandOne = 0.25;
const double colorBandTwo = 0.5;
const double colorBandThree = 0.75;

struct Color3 {
    double red;
    double green;
    double blue;
};

const Color3 axisXColor = {0.9, 0.25, 0.25};
const Color3 axisYColor = {0.25, 0.85, 0.25};
const Color3 axisZColor = {0.3, 0.5, 1.0};
const Color3 pathColor = {1.0, 1.0, 1.0};
const Color3 startPointColor = {0.1, 1.0, 0.2};
const Color3 endPointColor = {1.0, 0.15, 0.15};
const Color3 stationaryPointColor = {1.0, 0.2, 0.85};
const Color3 buttonFillColor = {0.18, 0.21, 0.28};
const Color3 buttonBorderColor = {0.65, 0.72, 0.85};
const Color3 playIconColor = {0.2, 0.95, 0.45};
const Color3 resetIconColor = {0.35, 0.75, 1.0};
const Color3 backgroundColor = {0.08, 0.09, 0.12};

// Impostazioni di disegno
const double surfaceAlpha = 0.82;
const double mapCenterFactor = 0.5;
const float axisLineWidth = 1.5f;
const float pathLineWidth = 3.0f;
const float buttonLineWidth = 2.0f;
const float pointSize = 9.0f;
const double playLeftInset = 15.0;
const double playVerticalInset = 11.0;
const double playRightInset = 12.0;
const double resetIconHalfSize = 8.0;
const double resetCrossHalfLength = 13.0;
const double sceneClipDistance = 10.0;
const double zRangePadding = 1.0;
const double opaqueAlpha = 1.0;

// Angoli e zoom iniziali della camera
const double defaultRotX = -35.0;
const double defaultRotY = -35.0;
const double defaultViewSize = 1.65;
const double minViewSize = 0.4;
const double maxViewSize = 4.0;
const double dragSensitivity = 0.5;
const double zoomSensitivity = 0.12;
const double zoomPercentScale = 100.0;
const double wideAspectRatio = 1.0;
const int windowWidth = 960;
const int windowHeight = 720;

// Stato della camera per la rotazione e lo zoom col mouse
double rotX = defaultRotX;
double rotY = defaultRotY;
double viewSize = defaultViewSize;
bool isDragging = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;
std::string baseTitle = "Gradient Descent 3D";

// Stato dell'animazione graduale della traiettoria
const size_t initialVisiblePoints = 1;
size_t visiblePoints = initialVisiblePoints;
double lastStepTime = 0.0;
const double stepInterval = 0.15;  // secondi tra un punto e il successivo
const double maxAnimationSeconds = 8.0;

// Coordinate in pixel del pulsante "Replay" in alto a sinistra
const double btnX = 18.0;
const double btnY = 18.0;
const double btnW = 44.0;
const double btnH = 44.0;

// Coordinate in pixel del pulsante "Reset visuale" accanto al Replay
const double resetBtnX = 72.0;
const double resetBtnY = 18.0;
const double resetBtnW = 44.0;
const double resetBtnH = 44.0;

// Imposta un colore RGB definito tra le costanti della scena
void setColor(const Color3& color) {
    glColor3d(color.red, color.green, color.blue);
}

// Converte un valore da [inMin, inMax] in [outMin, outMax]
double mapRange(double value, double inMin, double inMax, double outMin, double outMax) {
    if (inMax <= inMin) {
        return mapCenterFactor * (outMin + outMax);
    }
    double t = (value - inMin) / (inMax - inMin);
    return outMin + t * (outMax - outMin);
}

// Controlla se un punto rientra nel dominio visualizzato [xmin, xmax] x [ymin, ymax]
bool isInsideDomain(const Point3& p, double xmin, double xmax, double ymin, double ymax) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z) && p.x >= xmin && p.x <= xmax && p.y >= ymin && p.y <= ymax;
}

// Controlla se le coordinate del click rientrano in un rettangolo (pulsante)
bool isInsideRect(double x, double y, double rx, double ry, double rw, double rh) {
    return x >= rx && x <= (rx + rw) && y >= ry && y <= (ry + rh);
}

// Assegna un colore RGBA in base all'altezza normalizzata t in [0, 1]
// (blu -> ciano -> verde -> giallo -> rosso) con leggera trasparenza
void setColorByHeight(double t, double alpha) {
    if (t < colorMin) t = colorMin;
    if (t > colorMax) t = colorMax;

    double r = colorMin;
    double g = colorMin;
    double b = colorMin;

    if (t < colorBandOne) {
        double k = t / colorBandOne;
        r = colorMin;
        g = k;
        b = colorMax;
    } else if (t < colorBandTwo) {
        double k = (t - colorBandOne) / colorBandOne;
        r = colorMin;
        g = colorMax;
        b = colorMax - k;
    } else if (t < colorBandThree) {
        double k = (t - colorBandTwo) / colorBandOne;
        r = k;
        g = colorMax;
        b = colorMin;
    } else {
        double k = (t - colorBandThree) / colorBandOne;
        r = colorMax;
        g = colorMax - k;
        b = colorMin;
    }

    glColor4d(r, g, b, alpha);
}

// Disegna i tre assi di riferimento e le rispettive lettere X, Y, Z con GL_LINES
void drawAxes() {
    glLineWidth(axisLineWidth);
    glBegin(GL_LINES);

    // Asse X (rosso)
    setColor(axisXColor);
    glVertex3d(sceneMin, sceneMin, sceneZMin);
    glVertex3d(axisEnd, sceneMin, sceneZMin);

    // Lettera X vicino alla punta dell'asse X
    glVertex3d(axisLabelNear, sceneMin, axisLabelTop);
    glVertex3d(axisLabelFar, sceneMin, axisLabelBottom);
    glVertex3d(axisLabelNear, sceneMin, axisLabelBottom);
    glVertex3d(axisLabelFar, sceneMin, axisLabelTop);

    // Asse Y (verde)
    setColor(axisYColor);
    glVertex3d(sceneMin, sceneMin, sceneZMin);
    glVertex3d(sceneMin, axisEnd, sceneZMin);

    // Lettera Y vicino alla punta dell'asse Y
    glVertex3d(sceneMin, axisLabelNear, axisLabelTop);
    glVertex3d(sceneMin, axisLabelMiddle, axisLabelCenter);
    glVertex3d(sceneMin, axisLabelFar, axisLabelTop);
    glVertex3d(sceneMin, axisLabelMiddle, axisLabelCenter);
    glVertex3d(sceneMin, axisLabelMiddle, axisLabelCenter);
    glVertex3d(sceneMin, axisLabelMiddle, axisLabelBottom);

    // Asse Z (blu)
    setColor(axisZColor);
    glVertex3d(sceneMin, sceneMin, sceneZMin);
    glVertex3d(sceneMin, sceneMin, zAxisEnd);

    // Lettera Z vicino alla punta dell'asse Z
    glVertex3d(zLabelLeft, sceneMin, zLabelTop);
    glVertex3d(zLabelRight, sceneMin, zLabelTop);
    glVertex3d(zLabelRight, sceneMin, zLabelTop);
    glVertex3d(zLabelLeft, sceneMin, zLabelBottom);
    glVertex3d(zLabelLeft, sceneMin, zLabelBottom);
    glVertex3d(zLabelRight, sceneMin, zLabelBottom);

    glEnd();
}

// Disegna la superficie 3D usando GL_TRIANGLES con leggera trasparenza
void drawSurface(const SurfaceMesh& mesh, double xmin, double xmax, double ymin, double ymax, double zmin, double zmax) {
    if (!mesh.hasValidPoints || mesh.triangles.empty()) {
        return;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_TRIANGLES);
    for (size_t i = 0; i < mesh.triangles.size(); ++i) {
        const Triangle& tri = mesh.triangles[i];

        double ax = mapRange(tri.a.x, xmin, xmax, sceneMin, sceneMax);
        double ay = mapRange(tri.a.y, ymin, ymax, sceneMin, sceneMax);
        double az = mapRange(tri.a.z, zmin, zmax, sceneZMin, sceneZMax);
        double at = mapRange(tri.a.z, zmin, zmax, colorMin, colorMax);

        double bx = mapRange(tri.b.x, xmin, xmax, sceneMin, sceneMax);
        double by = mapRange(tri.b.y, ymin, ymax, sceneMin, sceneMax);
        double bz = mapRange(tri.b.z, zmin, zmax, sceneZMin, sceneZMax);
        double bt = mapRange(tri.b.z, zmin, zmax, colorMin, colorMax);

        double cx = mapRange(tri.c.x, xmin, xmax, sceneMin, sceneMax);
        double cy = mapRange(tri.c.y, ymin, ymax, sceneMin, sceneMax);
        double cz = mapRange(tri.c.z, zmin, zmax, sceneZMin, sceneZMax);
        double ct = mapRange(tri.c.z, zmin, zmax, colorMin, colorMax);

        setColorByHeight(at, surfaceAlpha);
        glVertex3d(ax, ay, az);

        setColorByHeight(bt, surfaceAlpha);
        glVertex3d(bx, by, bz);

        setColorByHeight(ct, surfaceAlpha);
        glVertex3d(cx, cy, cz);
    }
    glEnd();

    glDisable(GL_BLEND);
}

// Disegna la traiettoria fino a maxCount punti con GL_LINE_STRIP.
// Interrompe il disegno appena la traiettoria esce dal dominio visualizzato.
void drawPath(const std::vector<Point3>& path, size_t maxCount, double xmin, double xmax, double ymin, double ymax, double zmin, double zmax) {
    if (path.empty() || maxCount == 0) {
        return;
    }

    size_t limit = (maxCount < path.size()) ? maxCount : path.size();
    // Traiettoria
    glLineWidth(pathLineWidth);
    setColor(pathColor);  // Bianco ben visibile sulla scala colori
    glBegin(GL_LINE_STRIP);
    for (size_t i = 0; i < limit; ++i) {
        if (!isInsideDomain(path[i], xmin, xmax, ymin, ymax)) {
            break;
        }
        double px = mapRange(path[i].x, xmin, xmax, sceneMin, sceneMax);
        double py = mapRange(path[i].y, ymin, ymax, sceneMin, sceneMax);
        double pz = mapRange(path[i].z, zmin, zmax, sceneZMin, sceneZMax) + zOffset;
        glVertex3d(px, py, pz);
    }
    glEnd();

    // Punti di partenza (verde brillante) e arrivo/posizione corrente (rosso brillante)
    glPointSize(pointSize);
    glBegin(GL_POINTS);

    if (isInsideDomain(path.front(), xmin, xmax, ymin, ymax)) {
        double sx = mapRange(path.front().x, xmin, xmax, sceneMin, sceneMax);
        double sy = mapRange(path.front().y, ymin, ymax, sceneMin, sceneMax);
        double sz = mapRange(path.front().z, zmin, zmax, sceneZMin, sceneZMax) + zOffset;
        if (path.size() == initialVisiblePoints) {
            setColor(stationaryPointColor);
        } else {
            setColor(startPointColor);
        }
        glVertex3d(sx, sy, sz);
    }

    // Troviamo l'ultimo punto valido dentro il dominio tra quelli attualmente visibili
    size_t lastVisible = 0;
    bool hasVisible = false;
    for (size_t i = 0; i < limit; ++i) {
        if (!isInsideDomain(path[i], xmin, xmax, ymin, ymax)) {
            break;
        }
        lastVisible = i;
        hasVisible = true;
    }

    if (hasVisible && lastVisible > 0) {
        double ex = mapRange(path[lastVisible].x, xmin, xmax, sceneMin, sceneMax);
        double ey = mapRange(path[lastVisible].y, ymin, ymax, sceneMin, sceneMax);
        double ez = mapRange(path[lastVisible].z, zmin, zmax, sceneZMin, sceneZMax) + zOffset;
        setColor(endPointColor);
        glVertex3d(ex, ey, ez);
    }

    glEnd();
}

// Disegna i due pulsanti 2D in alto a sinistra sopra la scena 3D: Replay e Reset visuale
void drawButtons(int width, int height) {
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(width), static_cast<double>(height), 0.0,
            sceneMin, sceneMax);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // --- Pulsante 1: Replay ---
    setColor(buttonFillColor);
    glBegin(GL_QUADS);
    glVertex2d(btnX, btnY);
    glVertex2d(btnX + btnW, btnY);
    glVertex2d(btnX + btnW, btnY + btnH);
    glVertex2d(btnX, btnY + btnH);
    glEnd();

    glLineWidth(buttonLineWidth);
    setColor(buttonBorderColor);
    glBegin(GL_LINE_LOOP);
    glVertex2d(btnX, btnY);
    glVertex2d(btnX + btnW, btnY);
    glVertex2d(btnX + btnW, btnY + btnH);
    glVertex2d(btnX, btnY + btnH);
    glEnd();

    // Icona triangolare "Play / Replay"
    setColor(playIconColor);
    glBegin(GL_TRIANGLES);
    glVertex2d(btnX + playLeftInset, btnY + playVerticalInset);
    glVertex2d(btnX + playLeftInset, btnY + btnH - playVerticalInset);
    glVertex2d(btnX + btnW - playRightInset, btnY + btnH * mapCenterFactor);
    glEnd();

    // --- Pulsante 2: Reset visuale ---
    setColor(buttonFillColor);
    glBegin(GL_QUADS);
    glVertex2d(resetBtnX, resetBtnY);
    glVertex2d(resetBtnX + resetBtnW, resetBtnY);
    glVertex2d(resetBtnX + resetBtnW, resetBtnY + resetBtnH);
    glVertex2d(resetBtnX, resetBtnY + resetBtnH);
    glEnd();

    glLineWidth(buttonLineWidth);
    setColor(buttonBorderColor);
    glBegin(GL_LINE_LOOP);
    glVertex2d(resetBtnX, resetBtnY);
    glVertex2d(resetBtnX + resetBtnW, resetBtnY);
    glVertex2d(resetBtnX + resetBtnW, resetBtnY + resetBtnH);
    glVertex2d(resetBtnX, resetBtnY + resetBtnH);
    glEnd();

    // Icona "Reset / Centra vista" (mirino)
    double cx = resetBtnX + resetBtnW * mapCenterFactor;
    double cy = resetBtnY + resetBtnH * mapCenterFactor;
    setColor(resetIconColor);
    glLineWidth(buttonLineWidth);
    glBegin(GL_LINE_LOOP);
    glVertex2d(cx - resetIconHalfSize, cy - resetIconHalfSize);
    glVertex2d(cx + resetIconHalfSize, cy - resetIconHalfSize);
    glVertex2d(cx + resetIconHalfSize, cy + resetIconHalfSize);
    glVertex2d(cx - resetIconHalfSize, cy + resetIconHalfSize);
    glEnd();

    glBegin(GL_LINES);
    glVertex2d(cx - resetCrossHalfLength, cy);
    glVertex2d(cx + resetCrossHalfLength, cy);
    glVertex2d(cx, cy - resetCrossHalfLength);
    glVertex2d(cx, cy + resetCrossHalfLength);
    glEnd();

    glEnable(GL_DEPTH_TEST);
}

// Per scrivere sul titolo della finestra grafica il livello di zoom
void updateWindowTitle(GLFWwindow* window) {
    int zoomPercent = static_cast<int>(std::round((defaultViewSize / viewSize) * zoomPercentScale));
    std::string title = baseTitle + "  [Zoom: " + std::to_string(zoomPercent) + "%]";
    glfwSetWindowTitle(window, title.c_str());
}

// Callback tastiera: Esc chiude, R fa ripartire l'animazione, C resetta la camera e lo zoom
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        } else if (key == GLFW_KEY_R) {
            visiblePoints = initialVisiblePoints;
            lastStepTime = glfwGetTime();
        } else if (key == GLFW_KEY_C) {
            rotX = defaultRotX;
            rotY = defaultRotY;
            viewSize = defaultViewSize;
            updateWindowTitle(window);
        }
    }
}

// Callback tasto sinistro del mouse: click sui pulsanti oppure inizio/fine trascinamento
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    (void)mods;
    if (button != GLFW_MOUSE_BUTTON_LEFT) {
        return;
    }

    if (action == GLFW_PRESS) {
        double mx = 0.0;
        double my = 0.0;
        glfwGetCursorPos(window, &mx, &my);

        if (isInsideRect(mx, my, btnX, btnY, btnW, btnH)) {
            visiblePoints = initialVisiblePoints;
            lastStepTime = glfwGetTime();
            isDragging = false;
        } else if (isInsideRect(mx, my, resetBtnX, resetBtnY, resetBtnW, resetBtnH)) {
            rotX = defaultRotX;
            rotY = defaultRotY;
            viewSize = defaultViewSize;
            updateWindowTitle(window);
            isDragging = false;
        } else {
            isDragging = true;
            lastMouseX = mx;
            lastMouseY = my;
        }
    } else if (action == GLFW_RELEASE) {
        isDragging = false;
    }
}

// Callback movimento del mouse: aggiorna gli angoli di rotazione mentre si trascina
void cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    (void)window;
    if (!isDragging) {
        return;
    }

    double dx = xpos - lastMouseX;
    double dy = ypos - lastMouseY;

    rotY += dx * dragSensitivity;
    rotX += dy * dragSensitivity;

    lastMouseX = xpos;
    lastMouseY = ypos;
}

// Callback rotellina del mouse: avvicina o allontana la vista
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    (void)window;
    (void)xoffset;

    viewSize -= yoffset * zoomSensitivity;
    if (viewSize < minViewSize) {
        viewSize = minViewSize;
    }
    if (viewSize > maxViewSize) {
        viewSize = maxViewSize;
    }
    updateWindowTitle(window);
}

}  // namespace

void showViewer(const SurfaceMesh& mesh, const std::vector<Point3>& path, double xmin, double xmax, double ymin, double ymax, const std::string& expr) {
    if (!glfwInit()) {
        std::cerr << "Errore: impossibile inizializzare GLFW.\n";
        return;
    }

    baseTitle = "Gradient Descent 3D - f(x, y) = " + expr;
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, baseTitle.c_str(), nullptr, nullptr);
    if (!window) {
        std::cerr << "Errore: impossibile creare la finestra GLFW.\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetScrollCallback(window, scrollCallback);

    // Resetta stato camera, zoom e animazione ad ogni apertura della finestra
    rotX = defaultRotX;
    rotY = defaultRotY;
    viewSize = defaultViewSize;
    isDragging = false;
    visiblePoints = initialVisiblePoints;
    lastStepTime = glfwGetTime();

    // Avvisa una volta sola se la traiettoria esce dalla regione visualizzata
    for (size_t i = 0; i < path.size(); ++i) {
        if (!isInsideDomain(path[i], xmin, xmax, ymin, ymax)) {
            std::cout << "\nAvviso: la traiettoria esce dal dominio visualizzato (visibile solo in parte).\n";
            break;
        }
    }

    // Calcola il range di z da usare per la normalizzazione
    double zmin = mesh.hasValidPoints ? mesh.zmin : sceneMin;
    double zmax = mesh.hasValidPoints ? mesh.zmax : sceneMax;
    if (zmax <= zmin) {
        zmin -= zRangePadding;
        zmax += zRangePadding;
    }

    glEnable(GL_DEPTH_TEST);
    glClearColor(static_cast<float>(backgroundColor.red),
                 static_cast<float>(backgroundColor.green),
                 static_cast<float>(backgroundColor.blue),
                 static_cast<float>(opaqueAlpha));

    while (!glfwWindowShouldClose(window)) {
        // Aggiorna il numero di punti visibili per l'animazione graduale
        double now = glfwGetTime();
        double interval = std::min(stepInterval, maxAnimationSeconds / static_cast<double>(path.size() + 1));
        if (visiblePoints < path.size() && (now - lastStepTime) >= interval) {
            size_t toAdd = static_cast<size_t>((now - lastStepTime) / interval);
            visiblePoints = std::min(path.size(), visiblePoints + toAdd);
            lastStepTime = now;
        }

        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        if (width <= 0 || height <= 0) {
            glfwPollEvents();
            continue;
        }

        double aspect = static_cast<double>(width) / static_cast<double>(height);
        glViewport(0, 0, width, height);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Proiezione ortografica semplice senza bisogno di GLU
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        if (aspect >= wideAspectRatio) {
            glOrtho(-viewSize * aspect, viewSize * aspect, -viewSize, viewSize,
                    -sceneClipDistance, sceneClipDistance);
        } else {
            glOrtho(-viewSize, viewSize, -viewSize / aspect, viewSize / aspect,
                    -sceneClipDistance, sceneClipDistance);
        }

        // Vista 3D ruotabile con il mouse
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotated(rotX, 1.0, 0.0, 0.0);
        glRotated(rotY, 0.0, 0.0, 1.0);

        drawAxes();
        drawSurface(mesh, xmin, xmax, ymin, ymax, zmin, zmax);
        drawPath(path, visiblePoints, xmin, xmax, ymin, ymax, zmin, zmax);

        // Pulsanti 2D disegnati sopra la scena
        drawButtons(width, height);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}

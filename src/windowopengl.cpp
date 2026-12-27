/**
 * Arquivo: windowopengl.cpp
 **/

// Copyright (c) 2010 UNIVERSIDADE DE PASSO FUNDO,  UNIVERSIDADE FEDERAL DO RIO GRANDE DO SUL, JONAS FERNANDO CECCON FITZ JÓIAS, LUIZ ANTÔNIO SERRANO CARNEIRO, IRACEMA SANTINO LANDO (ARTEFATOS DE PEDRA E MADEIRA), SOM ARTE DESIGN, STUDIO & PUBLICIDADE
//
//  Este arquivo é parte do programa Visualizador 3D-Gemas
//
//  Visualizador 3D-Gemas é um software livre; você pode redistribui-lo e/ou
//  modifica-lo dentro dos termos da Licença Pública Geral GNU como publicada pela Fundação do Software Livre (FSF);
//  na versão 3 da Licença.
//
//  Este programa é distribuido na esperança que possa ser  util,
//  mas SEM NENHUMA GARANTIA; sem uma garantia implicita de ADEQUAÇÂO a qualquer
//  MERCADO ou APLICAÇÃO EM PARTICULAR. Veja a
//  Licença Pública Geral GNU para maiores detalhes.
//
//  Você deve ter recebido uma cópia da Licença Pública Geral GNU
//  junto com este programa, se não, escreva para a Fundação do Software
//  Livre(FSF) Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
//
// Autores: Alexandre Lazaretti Zanatta, Álvaro Postal, Evandro Luis Viapiana, Eduardo Presser de Souza, Gildomar Borges Severo, Juliano Tonezer da Silva, Léo Afraneo Hartmann, Marcos José Brusso, Pedro Luiz Juchem, Victor Billy da Silva.

#include "windowopengl.hpp"
#include "mainwindowimpl.hpp"
#include <iostream>

WindowOpenGL::WindowOpenGL(QWidget* parent)
    : QOpenGLWidget(parent)
{
}

void WindowOpenGL::setStone(Object3D* newStone)
{
    stone_ = newStone;
}

Object3D* WindowOpenGL::getStone() const
{
    return stone_;
}

void WindowOpenGL::setModel(Object3D* newModel)
{
    model_ = newModel;
}

void WindowOpenGL::setPreShape(Object3D* newModel)
{
    preShape_ = newModel;
}

Object3D* WindowOpenGL::getModel() const
{
    return model_;
}

void WindowOpenGL::parametersPreview(int indexCam)
{
    // seleciona o tipo de matriz para a projeï¿½ï¿½o
    glMatrixMode(GL_PROJECTION);

    // limpa (zera) as matrizes
    glLoadIdentity();

    // Especifica e configura a projeï¿½ï¿½o perspectiva
    gluPerspective(cam_[indexCam].angle, cam_[indexCam].aspect, cam_[indexCam].begin, cam_[indexCam].end);

    // Especifica sistema de coordenadas do modelo
    glMatrixMode(GL_MODELVIEW);

    // Inicializa sistema de coordenadas do modelo
    glLoadIdentity();

    glTranslatef(-cam_[indexCam].positionX, -cam_[indexCam].positionY, -cam_[indexCam].positionZ);
    glRotatef(xRotCam_, 1.0, 0.0, 0.0);
    glRotatef(yRotCam_, 0.0, 1.0, 0.0);
    glRotatef(zRotCam_, 0.0, 0.0, 1.0);
    glTranslatef(cam_[indexCam].positionX, cam_[indexCam].positionY, cam_[indexCam].positionZ); // faz a camera voltar para posição de visualização

    // Especifica posiï¿½ï¿½o da camera (o observador) e do alvo
    if ((position_ != 5 && position_ != 6 && position_ != 3)) //   caso seja a visï¿½o superior e inferior
        gluLookAt(cam_[indexCam].positionX, cam_[indexCam].positionY, cam_[indexCam].positionZ, cam_[indexCam].targetX, cam_[indexCam].targetY, cam_[indexCam].targetZ, 0, 1, 0);
    else if (position_ == 3)
        gluLookAt(cam_[indexCam].positionX, cam_[indexCam].positionY, cam_[indexCam].positionZ, cam_[indexCam].targetX, cam_[indexCam].targetY, cam_[indexCam].targetZ, 0, 0, -1);
    else
        gluLookAt(cam_[indexCam].positionX, cam_[indexCam].positionY, cam_[indexCam].positionZ, cam_[indexCam].targetX, cam_[indexCam].targetY, cam_[indexCam].targetZ, 0, 0, 1);
}

void WindowOpenGL::paintGL()
{
    glClearColor(1, 1, 1, 1);
    // Limpa a janela de visualizaï¿½ï¿½o com a cor de fundo especificada
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // mostra o objteo em todas as viewports
    glEnable(GL_LIGHTING);
    glViewport(vision_[0].XBegin, vision_[0].YBegin, vision_[0].width, vision_[0].height);
    // configura a perspectiva e posiciona a camer
    parametersPreview(vision_[0].cam);

    GLfloat mvRaw[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mvRaw);
    const QMatrix4x4 mv = QMatrix4x4(mvRaw).transposed();
    if (!hasLastOrientation_ || mv != lastOrientation_) {
        lastOrientation_ = mv;
        hasLastOrientation_ = true;
        emit orientationChanged(mv);
    }

    static bool once = true;
    if (once) {
        once = false;
        Face f;
        f.normal.setX(0);
        f.normal.setY(0);
        f.normal.setZ(1);
        f.vertices[0].setX(-5);
        f.vertices[0].setY(-5);
        f.vertices[0].setZ(0);
        f.vertices[1].setX(5);
        f.vertices[1].setY(-5);
        f.vertices[1].setZ(0);
        f.vertices[2].setX(0);
        f.vertices[2].setY(5);
        f.vertices[2].setZ(0);
        Object3D debugObj;
        debugObj.setNumFaces(1);
        debugObj.setFormFaces(&f);
        debugObj.setVisible(true);
        debugObj.setTypePreview(solid);
        debugObj.setColor(QColor::fromRgbF(0.0, 1.0, 0.0, 1.0));
        debugObj.draw();
    }

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    // Composite transparent objects back-to-front without depth writes.
    glDepthMask(GL_FALSE);
    if (model_ && model_->getNumFaces() > 0)
        model_->draw();
    if (preShape_ && preShape_->getNumFaces() > 0)
        preShape_->draw();
    if (stone_ && stone_->getNumFaces() > 0)
        stone_->draw();
    glDepthMask(GL_TRUE);
}

void WindowOpenGL::initializeGL()
{
    // inicialização das variáveis de rotação de camera
    xRotCam_ = 0;
    yRotCam_ = 0;
    zRotCam_ = 0;

    // cor de fundo da janela (RGBA)

    switch (position_) {
    case 1: // frente
        cam_[0].positionX = 0;
        cam_[0].positionY = 0;
        cam_[0].positionZ = 80;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 0;
        cam_[1].positionY = 0;
        cam_[1].positionZ = 80;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 2: // traseira
        cam_[0].positionX = 0;
        cam_[0].positionY = 0;
        cam_[0].positionZ = -80;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 0;
        cam_[1].positionY = 0;
        cam_[1].positionZ = -80;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 3: // esquerdo
        cam_[0].positionX = -80;
        cam_[0].positionY = 0;
        cam_[0].positionZ = 0;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = -80;
        cam_[1].positionY = 0;
        cam_[1].positionZ = 0;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 4: // direita
        cam_[0].positionX = 80;
        cam_[0].positionY = 0;
        cam_[0].positionZ = 0;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 80;
        cam_[1].positionY = 0;
        cam_[1].positionZ = 0;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 5: // Superior
        cam_[0].positionX = 0;
        cam_[0].positionY = 80;
        cam_[0].positionZ = 0;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 0;
        cam_[1].positionY = 80;
        cam_[1].positionZ = 0;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 6: // inferior
        cam_[0].positionX = 0;
        cam_[0].positionY = -80;
        cam_[0].positionZ = 0;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 0;
        cam_[1].positionY = -80;
        cam_[1].positionZ = 0;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;

    case 7: // principal
        cam_[0].positionX = 0;
        cam_[0].positionY = 0;
        cam_[0].positionZ = 80;
        cam_[0].targetX = 0;
        cam_[0].targetY = 0;
        cam_[0].targetZ = 0;
        cam_[0].begin = 0.1;
        cam_[0].end = 5000.0;
        cam_[0].angle = 25;
        cam_[0].aspect = BEGINWIDTH / BEGINHEIGHT;
        // posicionamento da camera 1 ( eixos )
        cam_[1].positionX = 0;
        cam_[1].positionY = 0;
        cam_[1].positionZ = 80;
        cam_[1].targetX = 0;
        cam_[1].targetY = 0;
        cam_[1].targetZ = 0;
        cam_[1].begin = 0.1;
        cam_[1].end = 5000.0;
        cam_[1].angle = 25;
        cam_[1].aspect = PREVIEW_WIDTH / PREVIEW_HEIGHT;
        break;
    }

    // configura as visï¿½es
    vision_[0].XBegin = 0;
    vision_[0].width = BEGINWIDTH;
    vision_[0].YBegin = 0;
    vision_[0].height = BEGINHEIGHT;
    vision_[0].cam = 0;

    vision_[1].XBegin = 0;
    vision_[1].width = 100;
    vision_[1].YBegin = 0;
    vision_[1].height = 100;
    vision_[1].cam = 1;
    // posiï¿½ï¿½o da fonte de luz
    light_.position[0] = 0.0;
    light_.position[1] = 0.0;
    light_.position[2] = 400.0;
    light_.position[3] = 1.0;

    // cor e intensidade da luz ambiente
    light_.ambient[0] = 0.3;
    light_.ambient[1] = 0.3;
    light_.ambient[2] = 0.3;
    light_.ambient[3] = 0.3;

    // cor e intensidade da luz difusa
    light_.diffuse[0] = 0.7;
    light_.diffuse[1] = 0.7;
    light_.diffuse[2] = 0.7;
    light_.diffuse[3] = 1.0;

    // cor e intensidade da luz especular
    light_.specular[0] = 0.7;
    light_.specular[1] = 0.7;
    light_.specular[2] = 0.7;
    light_.specular[3] = 1.0;

    // cor e intensidade da especularidade
    light_.specularReflectance[0] = 1.0;
    light_.specularReflectance[1] = 1.0;
    light_.specularReflectance[2] = 1.0;
    light_.specularReflectance[3] = 1.0;

    if (stone_ && stone_->getFormFaces() == nullptr && stone_->getNumFaces() == 0)
        stone_->initialize();
    if (preShape_ && preShape_->getFormFaces() == nullptr && preShape_->getNumFaces() == 0)
        preShape_->initialize();
    if (model_ && model_->getFormFaces() == nullptr && model_->getNumFaces() == 0)
        model_->initialize();

    // Habilita o depth-buffering
    glEnable(GL_DEPTH_TEST);
    // ativa a remocao das faces ocultas
    glEnable(GL_CULL_FACE);
    // Habilita o modelo de colorizacao de Gouraud
    glShadeModel(GL_SMOOTH);
    // habilita calculo transparencia
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    definitionLighting();
}

void WindowOpenGL::resizeGL(int width, int height)
{
    glClearColor(0.9, 0.9, 0.9, 1.0);
    glViewport(0, 0, width, height);
    cam_[0].aspect = (float)width / (float)height;
    vision_[0].width = width;
    vision_[0].height = height;
}

void WindowOpenGL::mousePressEvent(QMouseEvent* event)
{
    lastPos_ = event->pos();
}

void WindowOpenGL::mouseMoveEvent(QMouseEvent* event)
{
    const QPoint currentPos = event->position().toPoint();

    if (event->buttons() & Qt::LeftButton) {
        if (currentPos.x() > lastPos_.x()) {
            yRotCam_ += ROTATE_STEP;
            if (yRotCam_ > 360)
                yRotCam_ = 0;
        }
        if (currentPos.x() < lastPos_.x()) {
            yRotCam_ -= ROTATE_STEP;
            if (yRotCam_ < -360)
                yRotCam_ = 0;
        }
        if (currentPos.y() > lastPos_.y()) {
            xRotCam_ += ROTATE_STEP;
            if (xRotCam_ > 360)
                xRotCam_ = 0;
        }
        if (currentPos.y() < lastPos_.y()) {
            xRotCam_ -= ROTATE_STEP;
            if (xRotCam_ < -360)
                xRotCam_ = 0;
        }
    } else if (event->buttons() & Qt::RightButton) {
        if (currentPos.x() < lastPos_.x()) {
            zRotCam_ -= ROTATE_STEP;
            if (zRotCam_ < -360)
                zRotCam_ = 0;
        }
        if (currentPos.x() > lastPos_.x()) {
            zRotCam_ += ROTATE_STEP;
            if (zRotCam_ > 360)
                zRotCam_ = 0;
        }
    }

    update();
    lastPos_ = currentPos;
}

void WindowOpenGL::zoom(int value)
{
    if (value == -1 && cam_[0].angle <= 5)
        return;
    if (value == 1 && cam_[0].angle >= 100)
        return;
    else
        cam_[0].angle += (value * ZOOM_STEP);
    update();
}

void WindowOpenGL::setObject3D(bool flag)
{
    stone_->setVisible(flag);
    model_->setVisible(flag);
    preShape_->setVisible(flag);
}

void WindowOpenGL::resetCamera()
{
    xRotCam_ = 0;
    yRotCam_ = 0;
    zRotCam_ = 0;
    cam_[0].angle = 25;
    update();
}

void WindowOpenGL::setChangeAxis(bool newAxis)
{
    changeAxis_ = newAxis;
    update();
}

bool WindowOpenGL::getChangeAxis() const
{
    return changeAxis_;
}

void WindowOpenGL::setPosition(int newPosition)
{
    position_ = newPosition;
}

void WindowOpenGL::definitionLighting()
{
    // habilita iluminacao
    glEnable(GL_LIGHTING);

    // Ativa o uso da luz ambiente
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_.ambient);

    // habilita e configura a luz 0 (podem ter 8. de 0 a 7)
    // posicao da luz no universo
    glLightfv(GL_LIGHT0, GL_POSITION, light_.position);

    // configura a luz ambiente
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_.ambient);
    // configura a luz difusa
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_.diffuse);
    // configura a luz especular
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_.specular);

    // habilita a luz 0
    glEnable(GL_LIGHT0);

    // habilita a cor do material no calculo das cores do objeto
    glEnable(GL_COLOR_MATERIAL);

    // Define a reflexao do material
    glMaterialfv(GL_FRONT, GL_SPECULAR, light_.specularReflectance);

    // define o brilho do material
    glMateriali(GL_FRONT, GL_SHININESS, 3);
}

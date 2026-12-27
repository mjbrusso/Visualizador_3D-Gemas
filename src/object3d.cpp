/**
 * Arquivo: object3d.cpp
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

#include "object3d.hpp"
#include <iostream>

Object3D::Object3D()
{
    initialize();
}

void Object3D::initialize()
{
    setTypePreview(solidAndWire);
    angle_.setX(0);
    angle_.setY(0);
    angle_.setZ(0);
    dimension_.setX(0.0); // 0
    dimension_.setY(0.0);
    dimension_.setZ(0.0);
    scale_.setX(1.0); // 1
    scale_.setY(1.0);
    scale_.setZ(1.0);
    setNumFaces(0);
    alpha_ = 1.0;
    setVisible(true);
}

void Object3D::draw()
{
    int i;
    if (!visible_ || numFaces_ == 0) {
        return; // Não desenha os objetos, não exibe a gema e as pré-formas
    }
    glPushMatrix();

    glRotatef(sigma_, 0, 1, 0);

    glRotatef(angle_.getX(), 1, 0, 0);
    glRotatef(angle_.getY(), 0, 1, 0);
    glRotatef(angle_.getZ(), 0, 0, 1);

    // a translação de ser negative - Bily - gildo
    glTranslatef(-dimension_.getX(), -dimension_.getY(), -dimension_.getZ());

    glScalef(scale_.getX(), scale_.getY(), scale_.getZ());

    glColor4f((float)color_.redF(), (float)color_.greenF(), (float)color_.blueF(), alpha_);

    glLineWidth(1);
    // desenha todas as faces da gema
    for (i = 0; i < numFaces_; i++) {
        // vetor normal da faces - para onde a face estï¿½ apontando, virada
        glNormal3f(formFaces_[i].normal.getX(), formFaces_[i].normal.getY(), formFaces_[i].normal.getZ());
        // escolhe o tipo de visualizaï¿½ï¿½o : sï¿½lida, wireframe, sï¿½lida/wireframe ou pontos
        switch (typePreview_) {
            // solida e solida com wireframe
        case solid:

        case solidAndWire:
            glBegin(GL_TRIANGLES);
            glVertex3f(formFaces_[i].vertices[0].getX(), formFaces_[i].vertices[0].getY(), formFaces_[i].vertices[0].getZ());
            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());
            glVertex3f(formFaces_[i].vertices[2].getX(), formFaces_[i].vertices[2].getY(), formFaces_[i].vertices[2].getZ());
            glEnd();
            break;

        case wireframe: // wireframe
            glLineWidth(1);
            glBegin(GL_LINE_LOOP);
            glVertex3f(formFaces_[i].vertices[0].getX(), formFaces_[i].vertices[0].getY(), formFaces_[i].vertices[0].getZ());
            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());

            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());
            glVertex3f(formFaces_[i].vertices[2].getX(), formFaces_[i].vertices[2].getY(), formFaces_[i].vertices[2].getZ());
            glEnd();
            break;

        case point: // pontos
            glPointSize(2);
            glBegin(GL_POINTS);
            glVertex3f(formFaces_[i].vertices[0].getX(), formFaces_[i].vertices[0].getY(), formFaces_[i].vertices[0].getZ());
            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());
            glVertex3f(formFaces_[i].vertices[2].getX(), formFaces_[i].vertices[2].getY(), formFaces_[i].vertices[2].getZ());
            glEnd();
            break;
        }
    }
    // se for solida com wireframe desenha as linhas sobre o solido jah desenhado
    if (typePreview_ == solidAndWire) {
        glEnable(GL_LINE_SMOOTH); // antialising
        glLineWidth(1);
        for (i = 0; i < numFaces_; i++) {
            glBegin(GL_LINE_LOOP);
            glVertex3f(formFaces_[i].vertices[0].getX(), formFaces_[i].vertices[0].getY(), formFaces_[i].vertices[0].getZ());
            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());

            glVertex3f(formFaces_[i].vertices[1].getX(), formFaces_[i].vertices[1].getY(), formFaces_[i].vertices[1].getZ());
            glVertex3f(formFaces_[i].vertices[2].getX(), formFaces_[i].vertices[2].getY(), formFaces_[i].vertices[2].getZ());
            glEnd();
        }
    }
    glPopMatrix(); // fim de tudo

}

void Object3D::rotate(int value, char newAngle)
{
    switch (newAngle) {
    case 'x':
        angle_.setX(angle_.getX() + 1 * value);
        // angle_.setX(value);
        break;
    case 'y':
        angle_.setY(angle_.getY() + 1 * value);
        // angle_.setY(value);
        break;
    case 'z':
        angle_.setZ(value);
        break;
    }
    draw();
}

void Object3D::changeScale(int value)
{

    if (value == 1) {
        scale_.setY(scale_.getY() + 0.1 * value);
        scale_.setX(scale_.getX() + 0.1 * value);
        scale_.setZ(scale_.getZ() + 0.1 * value);
    }
    if (value == -1 && scale_.getX() > 0.1) {
        scale_.setX(scale_.getX() - 0.1);
        scale_.setY(scale_.getY() - 0.1);
        scale_.setZ(scale_.getZ() - 0.1);
    }
    draw();
}

void Object3D::changeColor(int value)
{
    setColor(value);
    draw();
}

void Object3D::setAlpha(float value)
{
    alpha_ = value / 100;
    draw();
}

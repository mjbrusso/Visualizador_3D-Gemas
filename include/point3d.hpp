/**
 *
 * Arquivo:   point3d.hpp
 * Descricao: Ponto tridimensional, formado por x, y, z
 * Versao:    1.0
 * Autores:   Projeto 3D-Gemas
 *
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
//  Autores: Alexandre Lazaretti Zanatta, Álvaro Postal, Evandro Luis Viapiana, Eduardo Presser de Souza, Gildomar Borges Severo, Juliano Tonezer da Silva, Léo Afraneo Hartmann, Marcos José Brusso, Pedro Luiz Juchem, Victor Billy da Silva.

#pragma once

//
#include <GL/gl.h>
#include <QString>

//
class Point3D {

public:
    Point3D() = default;

    void setX(GLfloat newX)
    {
        x_ = newX;
    }

    [[nodiscard]] GLfloat getX() const
    {
        return x_;
    }

    void setY(GLfloat newY)
    {
        y_ = newY;
    }

    [[nodiscard]] GLfloat getY() const
    {
        return y_;
    }

    void setZ(GLfloat newZ)
    {
        z_ = newZ;
    }

    [[nodiscard]] GLfloat getZ() const
    {
        return z_;
    }

    [[nodiscard]] QString toString() const
    {
        return "X= " + QString::number(x_, 'f', 1) + " Y= " + QString::number(y_, 'f', 1) + " Z= " + QString::number(z_, 'f', 1);
    }

private:
    GLfloat x_ = 0.0f;
    GLfloat y_ = 0.0f;
    GLfloat z_ = 0.0f;
};

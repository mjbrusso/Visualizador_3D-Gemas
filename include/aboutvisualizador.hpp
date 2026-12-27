/**
 *
 * Arquivo:   aboutVisualizador.hpp
 * Descricao: Dialog unificado "Sobre o Visualizador 3D-Gemas" (v2.0)
 * Versao:    2.0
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
// Autores: Alexandre Lazaretti Zanatta, Álvaro Postal, Evandro Luis Viapiana, Eduardo Presser de Souza, Gildomar Borges Severo, Juliano Tonezer da Silva, Léo Afraneo Hartmann, Marcos José Brusso, Pedro Luiz Juchem, Victor Billy da Silva.

#pragma once

#include "gemwidgets.hpp"
#include <QDialog>
#include <QList>

class QLabel;
class QTabWidget;

class AboutVisualizador : public QDialog {
    Q_OBJECT

public:
    explicit AboutVisualizador(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());

    void setTheme(const GemTheme& theme);
    void setCurrentTab(int index);

private:
    struct LinkEntry {
        QLabel* label;
        QString url;
        QString text;
    };

    QWidget* buildHeader();
    QWidget* buildAboutTab();
    QWidget* buildProjectTab();
    QWidget* buildInstitutionsTab();
    QWidget* buildTeamTab();
    QWidget* buildLicenseTab();
    QWidget* buildFooter();

    QLabel* makeSectionTitle(const QString& text, QWidget* parent = nullptr);
    QLabel* makeLinkLabel(const QString& url, const QString& text, QWidget* parent = nullptr);
    QWidget* makeInstitutionCard(const QString& logoPath,
                                 const QString& name,
                                 const QString& subtitle,
                                 const QString& url,
                                 QWidget* parent = nullptr);
    void updateLinkStyles();

    QLabel* headerIconLabel_ = nullptr;
    QTabWidget* tabWidget_ = nullptr;
    QList<LinkEntry> links_;
    GemTheme theme_;
};

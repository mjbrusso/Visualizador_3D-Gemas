/**
 * Arquivo: aboutVisualizador.cpp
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

#include "aboutvisualizador.hpp"

#include <QClipboard>
#include <QFile>
#include <QFrame>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSysInfo>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

#ifndef APP_VERSION
#define APP_VERSION "2.0"
#endif

namespace
{

QFrame* makeCardFrame(QWidget* parent = nullptr)
{
    auto* frame = new QFrame(parent);
    frame->setFrameShape(QFrame::NoFrame);
    frame->setProperty("card", true);
    return frame;
}

QWidget* wrapScrollable(QWidget* content, QWidget* parent = nullptr)
{
    auto* scroll = new QScrollArea(parent);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setWidget(content);
    return scroll;
}

QLabel* makeBodyLabel(const QString& text, QWidget* parent = nullptr, bool muted = false)
{
    auto* label = new QLabel(text, parent);
    label->setWordWrap(true);
    if (muted) {
        label->setProperty("muted", true);
    }
    return label;
}

} // namespace

AboutVisualizador::AboutVisualizador(QWidget* parent, Qt::WindowFlags f)
    : QDialog(parent, f)
{
    setWindowModality(Qt::ApplicationModal);
    setWindowTitle(tr("Sobre o Visualizador 3D-Gemas"));
    setAttribute(Qt::WA_DeleteOnClose, false);
    resize(740, 560);
    setMinimumSize(620, 440);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(20, 20, 20, 16);
    root->setSpacing(14);

    root->addWidget(buildHeader());

    tabWidget_ = new QTabWidget(this);
    tabWidget_->setObjectName(QStringLiteral("aboutTabWidget"));
    tabWidget_->setDocumentMode(false);
    tabWidget_->addTab(buildAboutTab(), tr("Sobre"));
    tabWidget_->addTab(buildProjectTab(), tr("Projeto"));
    tabWidget_->addTab(buildInstitutionsTab(), tr("Instituições"));
    tabWidget_->addTab(buildTeamTab(), tr("Equipe"));
    tabWidget_->addTab(buildLicenseTab(), tr("Licença"));
    tabWidget_->setCurrentIndex(0);

    root->addWidget(tabWidget_, 1);
    root->addWidget(buildFooter());
}

void AboutVisualizador::setTheme(const GemTheme& theme)
{
    theme_ = theme;
    if (headerIconLabel_) {
        const QIcon gemIcon = makeThemedIcon(QStringLiteral("gem"), theme_, 28);
        headerIconLabel_->setPixmap(gemIcon.pixmap(QSize(28, 28), QIcon::Normal, QIcon::On));
    }
    updateLinkStyles();
}

void AboutVisualizador::setCurrentTab(int index)
{
    if (tabWidget_ && index >= 0 && index < tabWidget_->count()) {
        tabWidget_->setCurrentIndex(index);
    }
}

void AboutVisualizador::updateLinkStyles()
{
    const QString accentHex = theme_.colors.contains(QStringLiteral("accent"))
        ? theme_.color(QStringLiteral("accent")).name(QColor::HexRgb)
        : QStringLiteral("#5B4FC7");

    for (const auto& entry : links_) {
        entry.label->setText(
            QStringLiteral("<a href=\"%1\" style=\"color:%2; text-decoration:none;\">%3</a>")
                .arg(entry.url, accentHex, entry.text));
    }
}

QLabel* AboutVisualizador::makeSectionTitle(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(text.toUpper(), parent);
    label->setProperty("sectionTitle", true);
    return label;
}

QLabel* AboutVisualizador::makeLinkLabel(const QString& url, const QString& text, QWidget* parent)
{
    auto* label = new QLabel(parent);
    label->setProperty("link", true);
    label->setOpenExternalLinks(true);
    label->setTextInteractionFlags(Qt::TextBrowserInteraction);
    label->setCursor(Qt::PointingHandCursor);
    links_.push_back({ label, url, text });
    return label;
}

QWidget* AboutVisualizador::buildHeader()
{
    auto* container = new QWidget(this);
    auto* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 4);
    layout->setSpacing(14);

    auto* iconBadge = new QFrame(container);
    iconBadge->setProperty("iconBadge", true);
    iconBadge->setFixedSize(52, 52);
    auto* badgeLayout = new QVBoxLayout(iconBadge);
    badgeLayout->setContentsMargins(0, 0, 0, 0);
    badgeLayout->setAlignment(Qt::AlignCenter);

    headerIconLabel_ = new QLabel(iconBadge);
    headerIconLabel_->setFixedSize(28, 28);
    headerIconLabel_->setAlignment(Qt::AlignCenter);
    badgeLayout->addWidget(headerIconLabel_);

    layout->addWidget(iconBadge);

    auto* textCol = new QVBoxLayout();
    textCol->setContentsMargins(0, 0, 0, 0);
    textCol->setSpacing(2);

    auto* titleRow = new QHBoxLayout();
    titleRow->setContentsMargins(0, 0, 0, 0);
    titleRow->setSpacing(8);

    auto* title = new QLabel(tr("Visualizador 3D-Gemas"), container);
    title->setProperty("dialogTitle", true);
    titleRow->addWidget(title);

    auto* versionBadge = new QLabel(QStringLiteral("v%1").arg(QStringLiteral(APP_VERSION)), container);
    versionBadge->setProperty("badge", true);
    titleRow->addWidget(versionBadge);
    titleRow->addStretch(1);

    auto* subtitle = makeBodyLabel(
        tr("Visualização 3D e diagramas de lapidação de gemas — Qt 6 & OpenGL"),
        container,
        true);

    textCol->addLayout(titleRow);
    textCol->addWidget(subtitle);
    layout->addLayout(textCol, 1);

    return container;
}

QWidget* AboutVisualizador::buildAboutTab()
{
    auto* page = new QWidget();
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 6, 4);
    layout->setSpacing(12);

    auto* descCard = makeCardFrame(page);
    auto* descLayout = new QVBoxLayout(descCard);
    descLayout->setContentsMargins(16, 14, 16, 16);
    descLayout->setSpacing(8);
    descLayout->addWidget(makeSectionTitle(tr("Sobre o software"), descCard));
    descLayout->addWidget(makeBodyLabel(
        tr("O Visualizador 3D-Gemas é resultante do projeto de pesquisa Digitalização 3D "
           "de gemas de pedras preciosas com software CAD de apoio ao projeto de lapidação "
           "(3D-Gemas)."),
        descCard));
    descLayout->addWidget(makeBodyLabel(
        tr("Ele permite a interação virtual com gemas digitalizadas (gemas 3D) e a "
           "visualização, em ordem de aproveitamento, dos modelos de lapidação pré-calculados "
           "pelo software Otimizador 3D-Gemas — além de gerar e imprimir os diagramas de "
           "lapidação correspondentes."),
        descCard));
    layout->addWidget(descCard);

    auto* infoCard = makeCardFrame(page);
    auto* infoLayout = new QVBoxLayout(infoCard);
    infoLayout->setContentsMargins(16, 14, 16, 14);
    infoLayout->setSpacing(10);
    infoLayout->addWidget(makeSectionTitle(tr("Ficha técnica"), infoCard));

    auto* grid = new QGridLayout();
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(6);

    const QList<QPair<QString, QString>> rows = {
        { tr("Versão"), QStringLiteral(APP_VERSION) },
        { tr("Framework"), QStringLiteral("Qt %1 (Widgets + OpenGL + SVG)").arg(QStringLiteral(QT_VERSION_STR)) },
        { tr("Licença"), tr("GNU General Public License v3 (GPLv3)") },
        { tr("Sistema"), QSysInfo::prettyProductName() },
    };
    for (int i = 0; i < rows.size(); ++i) {
        auto* keyLabel = new QLabel(rows[i].first, infoCard);
        keyLabel->setProperty("muted", true);
        auto* valLabel = new QLabel(rows[i].second, infoCard);
        valLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        valLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
        grid->addWidget(keyLabel, i, 0);
        grid->addWidget(valLabel, i, 1);
    }
    infoLayout->addLayout(grid);
    layout->addWidget(infoCard);

    layout->addStretch(1);
    return wrapScrollable(page, this);
}

QWidget* AboutVisualizador::buildProjectTab()
{
    auto* page = new QWidget();
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 6, 4);
    layout->setSpacing(12);

    auto* projCard = makeCardFrame(page);
    auto* projLayout = new QVBoxLayout(projCard);
    projLayout->setContentsMargins(16, 14, 16, 16);
    projLayout->setSpacing(8);
    projLayout->addWidget(makeSectionTitle(tr("Projeto 3D-Gemas"), projCard));
    projLayout->addWidget(makeBodyLabel(
        tr("Em síntese, o projeto 3D-Gemas consiste no desenvolvimento de uma solução "
           "tecnológica para auxiliar a lapidação, visando encontrar para cada gema o projeto "
           "que resulte no máximo aproveitamento de volume e rentabilidade."),
        projCard));
    projLayout->addWidget(makeBodyLabel(
        tr("Essa tecnologia é composta por dois produtos principais:"),
        projCard));

    auto* bullet1 = makeBodyLabel(tr("• Equipamento de digitalização tridimensional a laser."), projCard);
    auto* bullet2 = makeBodyLabel(
        tr("• Software de apoio ao projeto virtual de lapidação de gemas "
           "(Otimizador 3D-Gemas e Visualizador 3D-Gemas)."),
        projCard);
    bullet1->setContentsMargins(8, 0, 0, 0);
    bullet2->setContentsMargins(8, 0, 0, 0);
    projLayout->addWidget(bullet1);
    projLayout->addWidget(bullet2);
    layout->addWidget(projCard);

    auto* grantCard = makeCardFrame(page);
    auto* grantLayout = new QVBoxLayout(grantCard);
    grantLayout->setContentsMargins(16, 14, 16, 16);
    grantLayout->setSpacing(6);
    grantLayout->addWidget(makeSectionTitle(tr("Fomento"), grantCard));
    grantLayout->addWidget(makeBodyLabel(
        tr("Projeto aprovado no edital MCT/SEBRAE/FINEP — Ação Transversal — "
           "Cooperação ICTs - MPEs — 07/2006."),
        grantCard));
    layout->addWidget(grantCard);

    layout->addStretch(1);
    return wrapScrollable(page, this);
}

QWidget* AboutVisualizador::makeInstitutionCard(const QString& logoPath,
    const QString& name,
    const QString& subtitle,
    const QString& url,
    QWidget* parent)
{
    auto* card = makeCardFrame(parent);
    auto* layout = new QHBoxLayout(card);
    layout->setContentsMargins(12, 12, 14, 12);
    layout->setSpacing(12);

    auto* logoBox = new QFrame(card);
    logoBox->setProperty("logoBox", true);
    logoBox->setFixedSize(96, 56);
    auto* logoLayout = new QVBoxLayout(logoBox);
    logoLayout->setContentsMargins(6, 4, 6, 4);
    logoLayout->setAlignment(Qt::AlignCenter);

    auto* logoLabel = new QLabel(logoBox);
    logoLabel->setAlignment(Qt::AlignCenter);
    QPixmap pm(logoPath);
    if (!pm.isNull()) {
        logoLabel->setPixmap(pm.scaled(82, 46, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    logoLayout->addWidget(logoLabel);
    layout->addWidget(logoBox);

    auto* textCol = new QVBoxLayout();
    textCol->setContentsMargins(0, 0, 0, 0);
    textCol->setSpacing(2);

    auto* nameLabel = new QLabel(name, card);
    nameLabel->setProperty("cardTitle", true);
    nameLabel->setWordWrap(true);
    textCol->addWidget(nameLabel);

    if (!subtitle.isEmpty()) {
        textCol->addWidget(makeBodyLabel(subtitle, card, true));
    }
    if (!url.isEmpty()) {
        textCol->addWidget(makeLinkLabel(url, url, card));
    }
    textCol->addStretch(1);
    layout->addLayout(textCol, 1);

    return card;
}

QWidget* AboutVisualizador::buildInstitutionsTab()
{
    auto* page = new QWidget();
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 6, 4);
    layout->setSpacing(12);

    layout->addWidget(makeSectionTitle(tr("Entidades Executoras"), page));
    auto* execGrid = new QGridLayout();
    execGrid->setSpacing(10);
    execGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/upf.png"),
            tr("UPF"),
            tr("Universidade de Passo Fundo (executora)"),
            QStringLiteral("https://www.upf.br"),
            page),
        0, 0);
    execGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/ufrgs.png"),
            tr("UFRGS"),
            tr("Universidade Federal do Rio Grande do Sul (co-executora)"),
            QStringLiteral("https://www.ufrgs.br"),
            page),
        0, 1);
    layout->addLayout(execGrid);

    layout->addWidget(makeSectionTitle(tr("Apoio Financeiro"), page));
    auto* finGrid = new QGridLayout();
    finGrid->setSpacing(10);
    finGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/sebrae.png"),
            tr("SEBRAE"),
            tr("Serviço Brasileiro de Apoio às Micro e Pequenas Empresas"),
            QStringLiteral("https://www.sebrae.com.br"),
            page),
        0, 0);
    finGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/mct.png"),
            tr("MCT"),
            tr("Ministério da Ciência e Tecnologia"),
            QStringLiteral("https://www.gov.br/mcti"),
            page),
        0, 1);
    finGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/finep.png"),
            tr("FINEP"),
            tr("Financiadora de Estudos e Projetos"),
            QStringLiteral("https://www.finep.gov.br"),
            page),
        1, 0);
    finGrid->addWidget(
        makeInstitutionCard(QStringLiteral(":/Imagens/cnpq.png"),
            tr("CNPq"),
            tr("Conselho Nacional de Desenvolvimento Científico e Tecnológico"),
            QStringLiteral("https://www.gov.br/cnpq"),
            page),
        1, 1);
    layout->addLayout(finGrid);

    layout->addWidget(makeSectionTitle(tr("Empresas Intervenientes e de Apoio"), page));
    auto* mpeCard = makeCardFrame(page);
    auto* mpeLayout = new QVBoxLayout(mpeCard);
    mpeLayout->setContentsMargins(16, 14, 16, 14);
    mpeLayout->setSpacing(6);
    mpeLayout->addWidget(makeBodyLabel(
        tr("O projeto 3D-Gemas conta com 4 (quatro) MPEs intervenientes e 2 (duas) MPEs de "
           "apoio, definidas a partir do núcleo SEBRAE/Empreender 2006."),
        mpeCard,
        true));

    const QStringList partners = {
        tr("• Jonas Fernando Ceccon Fitz Jóias"),
        tr("• Luiz Antônio Serrano Carneiro"),
        tr("• Iracema Santino Lando (Artefatos de Pedra e Madeira)"),
        tr("• Som Arte Design, Studio & Publicidade"),
    };
    for (const QString& partner : partners) {
        auto* pLabel = makeBodyLabel(partner, mpeCard);
        pLabel->setContentsMargins(8, 0, 0, 0);
        mpeLayout->addWidget(pLabel);
    }
    mpeLayout->addWidget(makeBodyLabel(
        tr("Apoio: 2 MPEs oriundas do núcleo SEBRAE/Empreender 2006."),
        mpeCard,
        true));
    layout->addWidget(mpeCard);

    layout->addStretch(1);
    return wrapScrollable(page, this);
}

QWidget* AboutVisualizador::buildTeamTab()
{
    auto* page = new QWidget();
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 6, 4);
    layout->setSpacing(10);

    auto addGroupCard = [&](const QString& title, const QList<QPair<QString, QString>>& members) {
        auto* card = makeCardFrame(page);
        auto* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(16, 12, 16, 12);
        cardLayout->setSpacing(6);
        cardLayout->addWidget(makeSectionTitle(title, card));

        auto* grid = new QGridLayout();
        grid->setHorizontalSpacing(12);
        grid->setVerticalSpacing(4);
        for (int i = 0; i < members.size(); ++i) {
            auto* nameLabel = new QLabel(members[i].first, card);
            auto* roleLabel = makeBodyLabel(members[i].second, card, true);
            roleLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            grid->addWidget(nameLabel, i, 0);
            grid->addWidget(roleLabel, i, 1);
        }
        grid->setColumnStretch(0, 1);
        grid->setColumnStretch(1, 0);
        cardLayout->addLayout(grid);
        layout->addWidget(card);
    };

    addGroupCard(tr("Coordenação"), {
                                        { tr("Prof. Dr. Juliano Tonezer da Silva"), tr("UPF · tonezer@upf.br") },
                                        { tr("Prof. Dr. Léo Afraneo Hartmann"), tr("UFRGS · leo.hartmann@ufrgs.br") },
                                    });

    addGroupCard(tr("Professores — Universidade de Passo Fundo"), {
                                                                      { tr("Prof. Ms. Alexandre Lazaretti Zanatta"), tr("Computação") },
                                                                      { tr("Prof. Dr. Carlos Amaral Holbig"), tr("Computação") },
                                                                      { tr("Prof. Ms. Evandro Luís Viapiana"), tr("Computação") },
                                                                      { tr("Prof. Dr. Juliano Tonezer da Silva"), tr("Computação") },
                                                                      { tr("Prof. Dr. Marco Antônio Sandini Trentin"), tr("Computação") },
                                                                      { tr("Prof. Ms. Marcos José Brusso"), tr("Computação") },
                                                                      { tr("Prof. Dr. Nilson Luiz Masiero"), tr("Engenharia Mecânica") },
                                                                  });

    addGroupCard(tr("Professores — Universidade Federal do Rio Grande do Sul"), {
                                                                                    { tr("Prof. Dr. Léo Afraneo Hartmann"), tr("Instituto de Geociências") },
                                                                                    { tr("Prof. Dr. Pedro Luiz Juchem"), tr("Instituto de Geociências") },
                                                                                    { tr("Prof. Dr. João Batista da Paz Carvalho"), tr("Instituto de Matemática") },
                                                                                    { tr("Prof. Dr. Julio Cesar Ruiz Claeyssen"), tr("Instituto de Matemática") },
                                                                                });

    addGroupCard(tr("Bolsistas — Iniciação Tecnológica Industrial"), {
                                                                         { tr("Álvaro Postal"), tr("Ciência da Computação · 04/2008–08/2009") },
                                                                         { tr("Carlos Edmundo de Abreu e Lima Ipar"), tr("Eng. Mecânica · 04/2008–08/2009") },
                                                                         { tr("Cassia Cris Beckel"), tr("Matemática · 04/2009–08/2009") },
                                                                         { tr("Gildomar Borges Severo"), tr("Ciência da Computação · 03/2008–12/2008") },
                                                                         { tr("Henrique Becker"), tr("Ciência da Computação · 05/2009–08/2009") },
                                                                         { tr("Jonnas Fonini"), tr("Ciência da Computação · 05/2009–08/2009") },
                                                                         { tr("Matheus Lermen"), tr("Eng. de Produção Mecânica · 05/2009–") },
                                                                         { tr("Victor Billy da Silva"), tr("Ciência da Computação · 03/2009–") },
                                                                     });

    addGroupCard(tr("Bolsistas — Desenvolvimento Tecnológico Industrial"), {
                                                                               { tr("Alaerti Dalbosco"), tr("Ciência da Computação · 05/2009–08/2009") },
                                                                               { tr("Eduardo Presser de Souza"), tr("Desenho Industrial · 03/2009–") },
                                                                               { tr("Jonas Augusto Prediger"), tr("Ciência da Computação · 05/2009–") },
                                                                               { tr("Rafael Machado Comin"), tr("Ciência da Computação · 03/2008–03/2009") },
                                                                           });

    addGroupCard(tr("Serviços de Terceiros (Pessoa Jurídica)"), {
                                                                    { tr("Infosoft Informática LTDA"), QStringLiteral("http://infosoft.inf.br") },
                                                                });

    layout->addStretch(1);
    return wrapScrollable(page, this);
}

QWidget* AboutVisualizador::buildLicenseTab()
{
    auto* page = new QWidget();
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 4, 0, 4);
    layout->setSpacing(10);

    auto* topRow = new QHBoxLayout();
    topRow->setContentsMargins(2, 0, 2, 0);
    auto* label = makeSectionTitle(tr("GNU General Public License — Versão 3"), page);
    topRow->addWidget(label);
    topRow->addStretch(1);

    auto* copyBtn = new QPushButton(tr("Copiar licença"), page);
    copyBtn->setCursor(Qt::PointingHandCursor);
    topRow->addWidget(copyBtn);
    layout->addLayout(topRow);

    auto* viewer = new QPlainTextEdit(page);
    viewer->setReadOnly(true);
    QFile file(QStringLiteral(":/docs/LICENCE.TXT"));
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        viewer->setPlainText(QString::fromUtf8(file.readAll()));
    } else {
        viewer->setPlainText(tr("Não foi possível carregar o arquivo de licença (LICENCE.TXT)."));
    }
    layout->addWidget(viewer, 1);

    QObject::connect(copyBtn, &QPushButton::clicked, this, [copyBtn, viewer]() {
        if (auto* cb = QGuiApplication::clipboard()) {
            cb->setText(viewer->toPlainText());
        }
        copyBtn->setText(tr("Copiado!"));
        QTimer::singleShot(1500, copyBtn, [copyBtn]() {
            copyBtn->setText(tr("Copiar licença"));
        });
    });

    return page;
}

QWidget* AboutVisualizador::buildFooter()
{
    auto* container = new QWidget(this);
    auto* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 4, 0, 0);
    layout->setSpacing(12);

    auto* copyLabel = new QLabel(tr("© 2010–2026 Projeto 3D-Gemas · Software livre sob GPLv3"), container);
    copyLabel->setProperty("muted", true);
    layout->addWidget(copyLabel);
    layout->addStretch(1);

    auto* closeBtn = new QPushButton(tr("Fechar"), container);
    closeBtn->setProperty("primary", true);
    closeBtn->setDefault(true);
    closeBtn->setAutoDefault(true);
    closeBtn->setCursor(Qt::PointingHandCursor);
    QObject::connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    layout->addWidget(closeBtn);

    return container;
}

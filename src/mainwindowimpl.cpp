/**
 * Arquivo: mainwindowimpl.cpp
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

#include "mainwindowimpl.hpp"
#include <QFile>
#include <QGuiApplication>
#include <QLocale>
#include <QShortcut>
#include <QStyle>
#include <QStyleHints>

namespace {

constexpr bool kFollowSystemTheme = false; // true: segue o tema do SO (Qt >= 6.5)

QString fmtMm(const QString& raw)
{
    bool ok = false;
    const double v = raw.toDouble(&ok);
    return ok ? QLocale().toString(v, 'f', 2) + QStringLiteral(" mm") : raw;
}

} // namespace
//

MainWindowImpl::MainWindowImpl(QWidget* parent, Qt::WindowFlags f)
    : QMainWindow(parent, f)
    , aboutDialog_(this)
{
    setupUi(this);

    QObject::connect(sliderAlpha, &QSlider::valueChanged, this, [this](int value) {
        labelAlphaValue->setText(QString::number(value) + QStringLiteral(" %"));
    });
    labelAlphaValue->setText(QString::number(sliderAlpha->value()) + QStringLiteral(" %"));

    btnResetView->setDefaultAction(actionResetView);
    btnZoomIn->setDefaultAction(actionZoom);
    btnZoomOut->setDefaultAction(actionZoomOut);
    for (auto* b : { btnResetView, btnZoomIn, btnZoomOut }) {
        b->setIconSize(QSize(20, 20));
    }
    viewTitleBox->setAttribute(Qt::WA_TransparentForMouseEvents);
    gizmoHost->raise();
    orientationGizmo->setVisible(actionShowAxes->isChecked());

    connect(windowGL, &WindowOpenGL::orientationChanged,
        orientationGizmo, &OrientationGizmo::setOrientation, Qt::QueuedConnection);

    auto* increaseTransparency = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Up), this);
    increaseTransparency->setContext(Qt::ApplicationShortcut);
    QObject::connect(increaseTransparency, &QShortcut::activated, this, [this]() {
        if (sliderAlpha->isEnabled())
            sliderAlpha->setValue(qMin(sliderAlpha->maximum(), sliderAlpha->value() + 5));
    });

    auto* decreaseTransparency = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Down), this);
    decreaseTransparency->setContext(Qt::ApplicationShortcut);
    QObject::connect(decreaseTransparency, &QShortcut::activated, this, [this]() {
        if (sliderAlpha->isEnabled())
            sliderAlpha->setValue(qMax(sliderAlpha->minimum(), sliderAlpha->value() - 5));
    });

    treeWidgetModels->setItemDelegate(new ModelCardDelegate(treeWidgetModels));
    treeWidgetModels->setMouseTracking(true);
    windowGL->setPosition(7);
    windowGL->setStone(&stone_);
    windowGL->setPreShape(&preShape_);
    windowGL->setModel(&model_);
    windowGL->setChangeAxis(true);

    camera1->setPosition(1);
    camera1->setStone(&stone_);
    camera1->setPreShape(&preShape_);
    camera1->setModel(&model_);
    camera1->setChangeAxis(false);

    camera2->setPosition(5);
    camera2->setStone(&stone_);
    camera2->setPreShape(&preShape_);
    camera2->setModel(&model_);
    camera2->setChangeAxis(false);

    camera3->setPosition(6);
    camera3->setStone(&stone_);
    camera3->setPreShape(&preShape_);
    camera3->setModel(&model_);
    camera3->setChangeAxis(false);

    camera4->setPosition(3);
    camera4->setStone(&stone_);
    camera4->setPreShape(&preShape_);
    camera4->setModel(&model_);
    camera4->setChangeAxis(false);

    open_ = false;
    checkBoxGem->setChecked(true);
    checkBoxPreShape->setChecked(true);
    checkBoxModel->setChecked(false);
    enableComponent(false);
    applyTheme();
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    if (kFollowSystemTheme) {
        QObject::connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged,
            this, [this](Qt::ColorScheme) { applyTheme(); });
    }
#endif
}

void MainWindowImpl::applyTheme()
{
    bool dark = false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    if (kFollowSystemTheme) {
        dark = QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
    }
#endif
    QFile f(dark ? QStringLiteral(":/themes/gems-dark.qss")
                 : QStringLiteral(":/themes/gems-light.qss"));
    QString qss;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qss = QString::fromUtf8(f.readAll());
    }
    qApp->setStyleSheet(qss);
    theme_ = GemTheme::fromQss(qss);
    applyIcons();
    yieldGauge->setTheme(theme_);
    heightBar->setTheme(theme_);
    orientationGizmo->setTheme(theme_);
    aboutDialog_.setTheme(theme_);
    if (auto* delegate = qobject_cast<ModelCardDelegate*>(treeWidgetModels->itemDelegate())) {
        delegate->setTheme(theme_);
    }
    treeWidgetModels->viewport()->update();
}

void MainWindowImpl::applyIcons()
{
    const struct {
        QAction* action;
        const char* iconName;
    } map[] = {
        { actionOpenGem, "open" },
        { actionGenerateDiagram, "diagram" },
        { actionShowAxes, "axes" },
        { actionZoom, "zoom-in" },
        { actionZoomOut, "zoom-out" },
        { actionSolid, "solid" },
        { actionPoint, "points" },
        { actionWireframe, "wireframe" },
        { actionSolidWireframe, "solid-wire" },
        { actionResetView, "reset" },
        { actionColorGem, "gem" },
        { actionColorPreshape, "blob" },
        { actionColorModel, "facets" },
        { actionExit, "exit" },
        { actionCloseGem, "close" },
    };

    for (const auto& entry : map) {
        entry.action->setIcon(makeThemedIcon(QString::fromLatin1(entry.iconName), theme_, 24));
        QString tip = entry.action->text();
        tip.remove(QLatin1Char('&'));
        if (!entry.action->shortcut().isEmpty()) {
            tip += QStringLiteral(" (%1)").arg(entry.action->shortcut().toString(QKeySequence::NativeText));
        }
        entry.action->setToolTip(tip);
    }
}

void MainWindowImpl::setYield(const QString& rawPercent)
{
    bool ok = false;
    const double value = rawPercent.toDouble(&ok);
    if (rawPercent.isEmpty() || !ok) {
        yieldGauge->clear();
    } else {
        yieldGauge->setValue(value);
    }
}

void MainWindowImpl::ensureAtLeastOneView(QPushButton* clicked)
{
    if (!checkBoxGem->isChecked()
        && !checkBoxPreShape->isChecked()
        && !checkBoxModel->isChecked()) {
        clicked->setChecked(true);
    }
}

void MainWindowImpl::chooseFile(QString filter)
{
    // GLint numFaces=0;
    QString selectedXmlPath;

    selectedXmlPath = QFileDialog::getOpenFileName(this, tr("Abrir Gema"), QApplication::applicationDirPath() + "/Gem/", "" + filter);
    if (!selectedXmlPath.isNull()) {
        // Sempre limpar o estado anterior antes de abrir uma nova gema.
        // A primeira abertura estava pulando este reset porque open == false,
        // o que forçava a necessidade de abrir o arquivo uma segunda vez.
        stone_.setFormFaces(0);
        stone_.setNumFaces(0);
        stone_.initialize();
        stone_.setVisible(true);

        preShape_.setNumFaces(0);
        preShape_.setFormFaces(0);
        preShape_.initialize();
        preShape_.setVisible(true);

        model_.setNumFaces(0);
        model_.setFormFaces(0);
        model_.initialize();
        model_.setVisible(true);

        root_.clear();
        doc_.clear();
        child_.clear();

        preShapes_.clear(); // limpa o vector com as pre-formas
        cuttingModels_.clear(); // limpa o vector com os modelos de lapidação

        treeWidgetModels->clear(); // limpa a lista que contém as pre-formas.

        windowGL->resetCamera();
        camera1->resetCamera();
        camera2->resetCamera();
        camera3->resetCamera();
        camera4->resetCamera();

        restoreInitialStonePosition();
        restoreInitialStoneAngle();

        enableComponent(false);
        checkBoxGem->setChecked(true);
        checkBoxPreShape->setChecked(true);
        checkBoxModel->setChecked(false);
        sliderAlpha->setValue(50);
        windowGL->setObject3D(true);

        // chama a função loadXml para carregar os dados da Gema
        loadXml(selectedXmlPath);
    }
}

void MainWindowImpl::on_actionOpenGem_triggered()
{
    chooseFile("xml (*.xml)");
}

void MainWindowImpl::loadXml(QString path)
{
    index_ = 0;
    GLint numFaces = 0;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QFile::Text)) // Abre e testa se o arquivo XMl foi aberto
    {
        QMessageBox::critical(0, tr("Critical Error"), tr("Esta Gema ainda nao possui projeto de Lapidacao\nCannot open file XML %1").arg(path));
        return; // finaliza a função
    } else {
        if (!doc_.setContent(&file)) // copia o arquivo Xml para QDomDocument doc e testa o parser Xml(foi copiado corretamente)
        {
            QMessageBox::critical(0, tr("Critical Error"), tr("Erro no Projeto de lapidação\nParsing error for file XML %1").arg(path));
            file.close(); // Fecha o arquivo
            return; // finaliza a função
        }
        file.close(); // fecha o arquivo definitivamente

        root_ = doc_.documentElement(); // Ele acha o Tag pai Projeto

        child_ = root_.firstChild(); // Aponta child para o nodo filho Gema

        // lê as propriedades da gema dá preforma e mostras mas labels
        if (!root_.isNull()) {
            this->labelFileGem->setText(root_.attribute("Name"));
            this->labelOwner->setText(child_.firstChild().toElement().text());
            this->labelId->setText(child_.firstChild().nextSiblingElement("GemIdentity").toElement().text());
            this->labelDate->setText(child_.firstChild().nextSiblingElement("Date").toElement().text());
        } else {
            this->labelFileGem->setText("Não existe Projeto");
        }
        // aponta child para o filho da Gema-> Models -> ModelType
        child_ = root_.firstChild().firstChild().nextSiblingElement("Models").firstChild();
        // adiciona os nomes das PréForm nas treeWidgetModels
        // int countPreforma = 0;
        QTreeWidgetItem *typePreShape = nullptr, *firstShape = nullptr;
        while (!child_.isNull()) {
            if (child_.isElement()) {
                typePreShape = new QTreeWidgetItem(treeWidgetModels);
                if (firstShape == NULL)
                    firstShape = typePreShape;
                typePreShape->setText(0, child_.toElement().attribute("Name"));
                labelModelCount->setText(tr("%n modelo(s) disponível(is)", "", treeWidgetModels->topLevelItemCount()));

                //---------------------------------------------------------------------------------------------------------------------------
                preShape_.setFormFaces(STL::loadFaces(QApplication::applicationDirPath() + "/Models/" + child_.toElement().attribute("Name") + "/" + "P" + child_.toElement().attribute("Name") + ".stl", numFaces));
                preShape_.setNumFaces(numFaces);
                preShape_.setTypePreview(solid);
                preShape_.setColor(QColor::fromRgbF(0.4, 0.4, 0.0, 1.0)); // Abre o modelo com amarela
                preShape_.setAlpha(90);
                //-------------------------------------------------------------------------------------------------------
                Point3D newPoint;
                newPoint.setX(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                newPoint.setY(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                newPoint.setZ(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                preShape_.setScale(newPoint); // pegar escalado xml-> tem qe ser implementado
                //-----------------------------------------------------------------------------------------------------
                preShapes_.push_back(preShape_);
                numFaces = 0;
                //---------------------------------------------------------------------------------------------------------------------------
                //---------------------------------------------------------------------------------------------------------------------------
                model_.setFormFaces(STL::loadFaces(QApplication::applicationDirPath() + "/Models/" + child_.toElement().attribute("Name") + "/" + child_.toElement().attribute("Name") + ".stl", numFaces));
                model_.setNumFaces(numFaces);
                model_.setTypePreview(solid);
                model_.setColor(QColor::fromRgbF(0.6, 0.6, 0.0, 1.0)); // Abre o modelo com amarela
                model_.setAlpha(90);
                //-------------------------------------------------------------------------------------------------------
                newPoint.setX(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                newPoint.setY(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                newPoint.setZ(child_.firstChild().nextSiblingElement("Scale-Model").toElement().text().toFloat());
                model_.setScale(newPoint); // pegar escalado xml-> tem qe ser implementado
                //--------------------------------------------------------------------------------------------------------------
                cuttingModels_.push_back(model_);
                numFaces = 0;
                //---------------------------------------------------------------------------------------------------------------------------
            }
            child_ = child_.nextSiblingElement("ModelType");
        }
        if (firstShape != NULL) {
            index_ = 0;
            typePreShape = firstShape;
            treeWidgetModels->setCurrentItem(typePreShape, 0);
            treeWidgetModels->setCurrentIndex(treeWidgetModels->model()->index(0, 0));
            on_treeWidgetModels_itemSelectionChanged();
        }

        model_ = cuttingModels_[0];
        preShape_ = preShapes_[0];

        stone_.setVisible(true);
        preShape_.setVisible(true);
        model_.setVisible(true);
        checkBoxGem->setChecked(true);
        checkBoxPreShape->setChecked(true);
        checkBoxModel->setChecked(false);
        switchObject();

        // aponta child para o filho da Gema-> Models -> ModelType
        child_ = root_.firstChild().firstChild().nextSiblingElement("Models").firstChild();
        modelName_ = child_.toElement().attribute("Name");

        showProperties(child_);
        translateStone();
        rotateStone();
        updateCam();
    }

    //-----------------------------------------------------Leitura da Gema do xml---------------------------------------------------------------------------
    GLint sizeVert = 0, count = 0;
    Face* faceXml = 0;

    QDomNode meshData = root_.firstChild().firstChild().nextSiblingElement("meshData").firstChild(); // aponta para o nodo vertices
    sizeVert = meshData.toElement().attribute("sizeVertices").toInt(); // pega a quantidade de vertices que a gema possui
    numFaces = meshData.nextSiblingElement("faces").toElement().attribute("sizeFaces").toInt(); // pega a quantidade de faces que a gema possui

    if (faceXml)
        delete[] faceXml;

    faceXml = new Face[numFaces]; // faces lidas do Xml
    Point3D vertices[sizeVert]; // Vertices lidos do Xml

    meshData = meshData.firstChild(); // aponta para no nodo point filho do vertices

    while (!meshData.isNull()) {
        if (meshData.isElement()) {
            vertices[count].setX(meshData.toElement().attribute("x").toFloat());
            vertices[count].setY(meshData.toElement().attribute("y").toFloat());
            vertices[count].setZ(meshData.toElement().attribute("z").toFloat());
        }
        meshData = meshData.nextSibling();
        count++;
    }

    count = 0;
    meshData = root_.firstChild().firstChild().nextSiblingElement("meshData").firstChild().nextSiblingElement("faces").firstChild(); // aponta para index filho do nodo Faces

    while (!meshData.isNull()) {
        if (meshData.isElement()) {
            faceXml[count].normal.setX(meshData.toElement().attribute("normalX").toFloat());
            faceXml[count].normal.setY(meshData.toElement().attribute("normalY").toFloat());
            faceXml[count].normal.setZ(meshData.toElement().attribute("normalZ").toFloat());

            faceXml[count].vertices[0].setX(vertices[meshData.toElement().attribute("index1").toInt()].getX());
            faceXml[count].vertices[0].setY(vertices[meshData.toElement().attribute("index1").toInt()].getY());
            faceXml[count].vertices[0].setZ(vertices[meshData.toElement().attribute("index1").toInt()].getZ());

            faceXml[count].vertices[1].setX(vertices[meshData.toElement().attribute("index2").toInt()].getX());
            faceXml[count].vertices[1].setY(vertices[meshData.toElement().attribute("index2").toInt()].getY());
            faceXml[count].vertices[1].setZ(vertices[meshData.toElement().attribute("index2").toInt()].getZ());

            faceXml[count].vertices[2].setX(vertices[meshData.toElement().attribute("index3").toInt()].getX());
            faceXml[count].vertices[2].setY(vertices[meshData.toElement().attribute("index3").toInt()].getY());
            faceXml[count].vertices[2].setZ(vertices[meshData.toElement().attribute("index3").toInt()].getZ());
        }
        meshData = meshData.nextSibling();
        count++;
    }
    stone_.setFormFaces(faceXml);
    stone_.setNumFaces(numFaces);
    stone_.setVisible(true);
    stone_.setColor(QColor::fromRgbF(0.0, 0.0, 1.0, 1.0)); // seta a pedra para a cor azul
    stone_.setTypePreview(solid); // seta para modo de visualzação
    stone_.setAlpha(100 - sliderAlpha->value());
    stone_.setVisible(true);
    on_actionSolid_triggered();
    actionSolid->setChecked(true); // selecina botão do sólido
    captureInitialStonePosition(); // guarda a posição (dimension) inicial da Gema(Stone);
    captureInitialStoneAngle(); // guarda os angulos iniciais da gema
    checkBoxGem->setChecked(true);
    checkBoxPreShape->setChecked(true);
    checkBoxModel->setChecked(false);
    switchObject();
    updateCam();

    // Atualiza o desenho nas tab para que não ocorra distorção durante a criação do diagrama
    this->viewerTabWidget->setCurrentIndex(1);
    this->viewerTabWidget->setCurrentIndex(0);

    //--------------------------------------------------------------------------------------------------------------------------------------
    open_ = true;
    stone_.setVisible(true);
    preShape_.setVisible(true);
    model_.setVisible(true);
    windowGL->setObject3D(true);
    enableComponent(true); // habilita os componentes
    switchObject();
    updateCam();
}

void MainWindowImpl::showProperties(QDomNode& node)
{
    const QDomNode measures = node.firstChild().nextSiblingElement("Measures");
    const QDomNode preform = measures.firstChild().nextSiblingElement("Preform");
    const QString crown = preform.firstChild().toElement().text();
    const QString girdle = measures.firstChild().nextSiblingElement("Girdle").toElement().text();
    const QString pavilion = preform.firstChild().nextSiblingElement("Pavilion").toElement().text();
    const QString total = preform.firstChild().nextSiblingElement("Total").toElement().text();

    this->labelCrown->setText(fmtMm(crown));
    this->labelGirdle->setText(fmtMm(girdle));
    this->labelPavilion->setText(fmtMm(pavilion));
    this->labelHeightTotal->setText(fmtMm(total));
    this->heightBar->setValues(crown.toDouble(), girdle.toDouble(), pavilion.toDouble());

    this->labelTableM1->setText(fmtMm(measures.firstChild().nextSiblingElement("TableM1").toElement().text()));
    this->labelTableM2->setText(fmtMm(measures.firstChild().nextSiblingElement("TableM2").toElement().text()));
    this->labelGirdleL1->setText(fmtMm(measures.firstChild().nextSiblingElement("GirdleL1").toElement().text()));
    this->labelGirdleL2->setText(fmtMm(measures.firstChild().nextSiblingElement("GirdleL2").toElement().text()));

    setYield(node.firstChild().nextSiblingElement("Volume-Yield").toElement().text());
    updateCam();
}

void MainWindowImpl::on_treeWidgetModels_itemSelectionChanged()
{
    QTreeWidgetItem* typePreShape = treeWidgetModels->currentItem();
    if (!typePreShape) {
        return;
    }
    // Guarda na várial index o indice do modelo selecionado
    index_ = treeWidgetModels->indexOfTopLevelItem(typePreShape);
    if (index_ < 0 || index_ >= static_cast<int>(cuttingModels_.size()) || index_ >= static_cast<int>(preShapes_.size())) {
        return;
    }

    // Guarda nos objetos modelo e preShape  um cópia do modelolap[index] e preforma[index], utiliznado os mesmo para serem visualizados pelo usuário
    model_ = cuttingModels_[index_];
    preShape_ = preShapes_[index_];

    // guarda o nome do modelo q esta selecionado pelo usuário
    modelName_ = typePreShape->text(0);

    switchObject();

    // aponta node child para o nodo filho de Models -> ModelsType
    child_ = root_.firstChild().firstChild().nextSiblingElement("Models").firstChild();

    while (!child_.isNull()) {
        if (child_.toElement().attribute("Name") == typePreShape->text(0)) {
            showProperties(child_);
            translateStone();
            rotateStone();
            updateCam();
            return; // finaliza a função
        } else
            child_ = child_.nextSibling();
    }

    updateCam();
}

void MainWindowImpl::wheelEvent(QWheelEvent* event)
{
    int delta = event->angleDelta().y();
    if (delta < 0) { // se o valor for menor e que zero-> aumenta o zoom
        windowGL->zoom(-1);
        camera1->zoom(-1);
        camera2->zoom(-1);
        camera3->zoom(-1);
        camera4->zoom(-1);
    } else {
        windowGL->zoom(1);
        camera1->zoom(1);
        camera2->zoom(1);
        camera3->zoom(1);
        camera4->zoom(1);
    }
    // senão -> diminui o zoom
    event->accept();
    updateCam();
}

void MainWindowImpl::on_actionExit_triggered()
{
    this->close();
}

void MainWindowImpl::on_actionCloseGem_triggered()
{
    int reply;
    reply = QMessageBox::question(this, tr("CAD-Gemas Viewer"), tr("Você tem certeza que deseja fechar este arquivo?"), QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        treeWidgetModels->clear();
        windowGL->setObject3D(false);
        enableComponent(false);
        stone_.setFormFaces(0);
        stone_.setNumFaces(0);
        model_.setFormFaces(0);
        model_.setNumFaces(0);
        open_ = true;
    } else
        return;
}

void MainWindowImpl::enableComponent(bool flag)
{
    if (!flag) {
        this->labelFileGem->setText("");
        this->labelOwner->setText("");
        this->labelId->setText("");
        this->labelDate->setText("");
        this->labelCrown->setText("");
        this->labelGirdle->setText("");
        this->labelPavilion->setText("");
        this->labelHeightTotal->setText("");
        this->heightBar->clear();
        setYield(QString());
        this->labelModelCount->setText(QString());
        this->labelTableM1->setText("");
        this->labelTableM2->setText("");
        this->labelGirdleL1->setText("");
        this->labelGirdleL2->setText("");
        this->lblViewCaption->setText(QString());
        this->lblMainView->setText(QString());
        this->lblOtherViewCaption->setText(QString());
        this->lblOtherViewTitle->setText(QString());
    }
    windowGL->setEnabled(flag);
    orientationGizmo->setEnabled(flag);
    leftPanel->setEnabled(flag);
    rightPanel->setEnabled(flag);
    actionShowAxes->setEnabled(flag);
    actionCloseGem->setEnabled(flag);
    actionZoom->setEnabled(flag);
    actionZoomOut->setEnabled(flag);
    actionSolid->setEnabled(flag);
    actionWireframe->setEnabled(flag);
    actionSolidWireframe->setEnabled(flag);
    actionPoint->setEnabled(flag);
    actionResetView->setEnabled(flag);
    actionShowCameras->setEnabled(flag);
    actionGenerateDiagram->setEnabled(flag);
    viewerTabWidget->setEnabled(flag);
    actionColorPreshape->setEnabled(flag);
    actionColorGem->setEnabled(flag);
    actionColorModel->setEnabled(flag);
}

void MainWindowImpl::on_actionZoom_triggered()
{
    windowGL->zoom(-1);
    camera1->zoom(-1);
    camera2->zoom(-1);
    camera3->zoom(-1);
    camera4->zoom(-1);
}

void MainWindowImpl::on_actionZoomOut_triggered()
{
    windowGL->zoom(1);
    camera1->zoom(1);
    camera2->zoom(1);
    camera3->zoom(1);
    camera4->zoom(1);
}

void MainWindowImpl::on_actionSolid_triggered()
{
    stone_.setTypePreview(solid);
    actionSolid->setCheckable(true);
    actionSolid->setChecked(true);
    actionWireframe->setCheckable(false);
    actionWireframe->setChecked(false);
    actionSolidWireframe->setCheckable(false);
    actionSolidWireframe->setChecked(false);
    actionPoint->setCheckable(false);
    actionPoint->setChecked(false);
    updateCam();
}

void MainWindowImpl::on_actionWireframe_triggered()
{
    stone_.setTypePreview(wireframe);
    actionSolid->setCheckable(false);
    actionSolid->setChecked(false);
    actionWireframe->setCheckable(true);
    actionWireframe->setChecked(true);
    actionSolidWireframe->setCheckable(false);
    actionSolidWireframe->setChecked(false);
    actionPoint->setCheckable(false);
    actionPoint->setChecked(false);
    updateCam();
}

void MainWindowImpl::on_actionSolidWireframe_triggered()
{
    stone_.setTypePreview(solidAndWire);
    actionSolid->setCheckable(false);
    actionSolid->setChecked(false);
    actionWireframe->setCheckable(false);
    actionWireframe->setChecked(false);
    actionSolidWireframe->setCheckable(true);
    actionSolidWireframe->setChecked(true);
    actionPoint->setCheckable(false);
    actionPoint->setChecked(false);
    updateCam();
}

void MainWindowImpl::on_actionPoint_triggered()
{
    stone_.setTypePreview(point);
    actionSolid->setCheckable(false);
    actionSolid->setChecked(false);
    actionWireframe->setCheckable(false);
    actionWireframe->setChecked(false);
    actionSolidWireframe->setCheckable(false);
    actionSolidWireframe->setChecked(false);
    actionPoint->setCheckable(true);
    actionPoint->setChecked(true);
    updateCam();
}

void MainWindowImpl::on_actionResetView_triggered()
{
    windowGL->resetCamera();
    camera1->resetCamera();
    camera2->resetCamera();
    camera3->resetCamera();
    camera4->resetCamera();

    sliderAlpha->setValue(50);
    stone_.setAlpha(100 - sliderAlpha->value());

    actionShowAxes->setChecked(true);
    windowGL->setChangeAxis(true);
    orientationGizmo->setVisible(true);
    on_actionSolid_triggered();
    //-----------------------------------------------------------------------------------------
    stone_.setColor(QColor::fromRgbF(0.0, 0.0, 1.0, 1.0));

    for (std::vector<Object3D>::iterator it = preShapes_.begin(); it != preShapes_.end(); it++)
        it->setColor(QColor::fromRgbF(0.4, 0.4, 0.0, 1.0));
    preShape_ = preShapes_[index_];
    for (std::vector<Object3D>::iterator it = cuttingModels_.begin(); it != cuttingModels_.end(); it++)
        it->setColor(QColor::fromRgbF(0.6, 0.6, 0.0, 1.0));
    model_ = cuttingModels_[index_];
    //--------------------------------------------------------------------------------------------
    checkBoxPreShape->setChecked(true);
    checkBoxModel->setChecked(false);
    switchObject();
}

void MainWindowImpl::on_actionShowAxes_triggered()
{
    const bool visible = actionShowAxes->isChecked();
    windowGL->setChangeAxis(visible);
    orientationGizmo->setVisible(visible);
}

void MainWindowImpl::updateCam()
{
    windowGL->update();
    camera1->update();
    camera2->update();
    camera3->update();
    camera4->update();
}

void MainWindowImpl::captureInitialStonePosition() // guarda a posição inicial da gema
{
    initialStonePosition_ = stone_.getDimension();
}

void MainWindowImpl::restoreInitialStonePosition() // seta a gema para posição inicial
{
    Point3D newPoint;
    newPoint.setX(initialStonePosition_.getX());
    newPoint.setY(initialStonePosition_.getY());
    newPoint.setZ(initialStonePosition_.getZ());
    stone_.setDimension(newPoint);
    updateCam();
}

void MainWindowImpl::captureInitialStoneAngle() // guarda os angulos iniciais da gema
{
    initialStoneAngle_ = stone_.getAngle();
}

void MainWindowImpl::restoreInitialStoneAngle() // seta para os angulos iniciais da gema
{
    Point3D newPoint;
    newPoint.setX(initialStoneAngle_.getX());
    newPoint.setY(initialStoneAngle_.getY());
    newPoint.setZ(initialStoneAngle_.getZ());
    stone_.setAngle(newPoint);
}

void MainWindowImpl::rotateStone() // rotaciona a gema atraves do XML
{
    restoreInitialStoneAngle(); // eh necessário fazer  a gema Voltar ao angulo inicial para fazer as rotações corretamente
    Point3D newPoint;
    QDomElement gemCentering = child_.firstChild().nextSiblingElement("GemCentering").toElement();
    QDomElement rotate = gemCentering.firstChildElement("Rotate");
    newPoint.setX(rotate.firstChildElement("x").text().toFloat());
    newPoint.setY(rotate.firstChildElement("y").text().toFloat());
    newPoint.setZ(rotate.firstChildElement("z").text().toFloat());
    stone_.setAngle(newPoint);
    stone_.setSigma(gemCentering.firstChildElement("Sigma").text().toDouble());
}

void MainWindowImpl::translateStone() // translata a gema atraves do XML
{
    Point3D newPoint;
    QDomElement gemCentering = child_.firstChild().nextSiblingElement("GemCentering").toElement();
    QDomElement translate = gemCentering.firstChildElement("Translate");
    newPoint.setX(translate.firstChildElement("x").text().toFloat());
    newPoint.setY(translate.firstChildElement("y").text().toFloat());
    newPoint.setZ(translate.firstChildElement("z").text().toFloat());
    stone_.setDimension(newPoint);
}

void MainWindowImpl::on_sliderAlpha_valueChanged(int value)
{
    stone_.setAlpha(100 - value);
    updateCam();
}

//--DIAGRAMA
QString MainWindowImpl::getDiagramSaveFilePath(bool& openAfterSave)
{
    QFileDialog dialog(this, tr("Salvar diagrama"));
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setDefaultSuffix("pdf");
    dialog.setNameFilter(tr("Arquivo PDF (*.pdf)"));
    dialog.setDirectory(QDir::homePath());

    QString defaultFileName = root_.attribute("Name").replace(" ", "") + ".pdf";
    dialog.selectFile(defaultFileName);

    if (dialog.exec() != QDialog::Accepted)
        return QString();

    openAfterSave = QMessageBox::question(
        this,
        tr("Salvar diagrama"),
        tr("Deseja abrir o diagrama após salvar?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::Yes) == QMessageBox::Yes;

    QString filePath = dialog.selectedFiles().first();

    if (!filePath.toLower().endsWith(".pdf"))
        filePath += ".pdf";

    return filePath;
}

void MainWindowImpl::on_actionGenerateDiagram_triggered()
{
    if (!checkBoxPreShape->isChecked() || checkBoxModel->isChecked()) {
        int reply;
        reply = QMessageBox::question(this, tr("Visualizador 3D-Gemas"), tr("Para gerar o Diagrama de Lapidação, deve ser exibida somente a pré-forma. Deseja selecionar somente a pré-forma?"), QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            checkBoxPreShape->setChecked(true);
            checkBoxModel->setChecked(false);
            switchObject();
            on_actionGenerateDiagram_triggered();
        } else
            return;
    } else {
        // seta modelo solid
        stone_.setTypePreview(solid);
        this->viewerTabWidget->setCurrentIndex(1);
        updateCam();
        this->viewerTabWidget->setCurrentIndex(0);
        this->viewerTabWidget->setCurrentIndex(1);
        updateCam();

        bool openAfterSave = true;
        QString filePath = getDiagramSaveFilePath(openAfterSave);

        if (filePath.isEmpty())
            return;

        QImage img1 = camera1->grabFramebuffer();
        QImage img2 = camera2->grabFramebuffer();
        QImage img3 = camera3->grabFramebuffer();
        QImage img4 = camera4->grabFramebuffer();

        Diagram::generate(modelName_, filePath, root_, child_, img1, img2, img3, img4);

        if (openAfterSave) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
        }
    }
}

void MainWindowImpl::on_viewerTabWidget_currentChanged(int index)
{
    Q_UNUSED(index);
    if (this->viewerTabWidget->currentIndex() == 1)
        actionShowAxes->setEnabled(false);
    else
        actionShowAxes->setEnabled(true);
}

void MainWindowImpl::on_actionAboutQT_triggered()
{
    QApplication::aboutQt();
}

void MainWindowImpl::on_actionAbout_triggered()
{
    aboutDialog_.setCurrentTab(1);
    aboutDialog_.setWindowModality(Qt::ApplicationModal);
    aboutDialog_.show();
    aboutDialog_.raise();
    aboutDialog_.activateWindow();
}

void MainWindowImpl::on_actionAboutApp_triggered()
{
    aboutDialog_.setCurrentTab(0);
    aboutDialog_.setWindowModality(Qt::ApplicationModal);
    aboutDialog_.show();
    aboutDialog_.raise();
    aboutDialog_.activateWindow();
}

void MainWindowImpl::on_actionColorGem_triggered()
{
    QColor color = QColorDialog::getColor(Qt::blue, this);
    if (color.isValid())
        stone_.setColor(color);

    updateCam();
}

void MainWindowImpl::on_actionColorPreshape_triggered()
{
    QColor color = QColorDialog::getColor(Qt::yellow, this);
    if (color.isValid()) {
        for (std::vector<Object3D>::iterator it = preShapes_.begin(); it != preShapes_.end(); it++)
            it->setColor(color);
    }
    preShape_ = preShapes_[index_];
    updateCam();
}

void MainWindowImpl::on_actionColorModel_triggered()
{
    QColor color = QColorDialog::getColor(Qt::yellow, this);
    if (color.isValid()) {
        for (std::vector<Object3D>::iterator it = cuttingModels_.begin(); it != cuttingModels_.end(); it++)
            it->setColor(color);
    }

    model_ = cuttingModels_[index_];
    model_.setVisible(true);
    updateCam();
}

void MainWindowImpl::on_checkBoxPreShape_clicked()
{
    ensureAtLeastOneView(checkBoxPreShape);
    model_.setTypePreview(solid);
    switchObject();
}

void MainWindowImpl::on_checkBoxGem_clicked()
{
    ensureAtLeastOneView(checkBoxGem);
    model_.setTypePreview(solid);
    switchObject();
}

void MainWindowImpl::on_checkBoxModel_clicked()
{
    ensureAtLeastOneView(checkBoxModel);
    model_.setTypePreview(solid);
    switchObject();
}

void MainWindowImpl::switchObject()
{
    const bool showGem = checkBoxGem->isChecked();
    stone_.setVisible(showGem);
    stone_.setTypePreview(solid);

    const bool showPreShape = checkBoxPreShape->isChecked();
    const bool showModel = checkBoxModel->isChecked();
    preShape_.setVisible(showPreShape);
    model_.setVisible(showModel);
    actionColorPreshape->setEnabled(showPreShape);
    actionColorGem->setEnabled(showGem);
    actionColorModel->setEnabled(showModel);

    QString caption;
    if (showPreShape && showModel) {
        caption = tr("Pré-forma e modelo de lapidação");
    } else if (showPreShape) {
        caption = tr("Pré-forma");
    } else if (showModel) {
        caption = tr("Modelo de lapidação");
    } else if (showGem) {
        caption = tr("Somente gema");
    } else {
        caption = tr("Nenhum objeto");
    }

    lblViewCaption->setText(caption.toUpper());
    lblMainView->setText(modelName_);
    lblOtherViewCaption->setText(caption.toUpper());
    lblOtherViewTitle->setText(modelName_);

    updateCam();
}

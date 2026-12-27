/**
 * Arquivo: diagram.cpp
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

#include "diagram.hpp"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFontMetricsF>
#include <QLocale>
#include <QMarginsF>
#include <QPainter>
#include <QPageLayout>
#include <QPageSize>

namespace {

const QColor kBgSoft(QStringLiteral("#F3F3F8"));
const QColor kCardBg(QStringLiteral("#FFFFFF"));
const QColor kBorder(QStringLiteral("#DADCE8"));
const QColor kText(QStringLiteral("#1F2033"));
const QColor kMuted(QStringLiteral("#5F6080"));
const QColor kAccent(QStringLiteral("#5B4FC7"));
const QColor kSoftAccent(QStringLiteral("#E6E2FF"));

QString fmtNumber(const QString& raw, const QString& unit = QString(), int decimals = 2)
{
    const QString trimmed = raw.trimmed();
    if (trimmed.isEmpty()) {
        return QStringLiteral("—");
    }
    bool ok = false;
    const double val = trimmed.toDouble(&ok);
    const QString num = ok ? QLocale().toString(val, 'f', decimals) : trimmed;
    return unit.isEmpty() ? num : (num + QLatin1Char(' ') + unit);
}

QString fmtText(const QString& raw)
{
    const QString trimmed = raw.trimmed();
    return trimmed.isEmpty() ? QStringLiteral("—") : trimmed;
}

QFont makeUiFont(qreal pt, QFont::Weight weight = QFont::Normal)
{
    QFont f(QStringLiteral("Inter"));
    f.setStyleHint(QFont::SansSerif);
    f.setPointSizeF(pt);
    f.setWeight(weight);
    return f;
}

QFont makeMonoFont(qreal pt, QFont::Weight weight = QFont::Normal)
{
    QFont f(QStringLiteral("JetBrains Mono"));
    f.setStyleHint(QFont::Monospace);
    f.setPointSizeF(pt);
    f.setWeight(weight);
    return f;
}

void drawCard(QPainter& painter, const QRectF& rect, const QColor& fill = kCardBg, qreal radius = 26.0)
{
    painter.save();
    painter.setPen(QPen(kBorder, 2.0));
    painter.setBrush(fill);
    painter.drawRoundedRect(rect, radius, radius);
    painter.restore();
}

void drawSectionTitle(QPainter& painter, qreal x, qreal y, const QString& title)
{
    painter.save();
    painter.setPen(Qt::NoPen);
    painter.setBrush(kAccent);
    painter.drawRoundedRect(QRectF(x, y + 4.0, 8.0, 28.0), 4.0, 4.0);

    painter.setPen(kMuted);
    painter.setFont(makeUiFont(8.5, QFont::Bold));
    painter.drawText(QRectF(x + 20.0, y, 800.0, 36.0), Qt::AlignLeft | Qt::AlignVCenter, title.toUpper());
    painter.restore();
}

void drawKeyValue(QPainter& painter, qreal x, qreal y, qreal width, const QString& label, const QString& value, bool mono = false)
{
    painter.save();
    const qreal rowH = 45.0;
    painter.setPen(kMuted);
    painter.setFont(makeUiFont(9.0));
    painter.drawText(QRectF(x, y, width * 0.46, rowH), Qt::AlignLeft | Qt::AlignVCenter, label);

    painter.setPen(kText);
    painter.setFont(mono ? makeMonoFont(9.0, QFont::Medium) : makeUiFont(9.0, QFont::Medium));
    painter.drawText(QRectF(x + width * 0.46, y, width * 0.54, rowH), Qt::AlignRight | Qt::AlignVCenter, value);
    painter.restore();
}

void drawHeader(QPainter& painter,
                const QRectF& rect,
                const QString& caption,
                const QString& title,
                const QString& subtitle)
{
    painter.save();

    painter.setPen(kMuted);
    painter.setFont(makeUiFont(8.5, QFont::Bold));
    painter.drawText(QRectF(rect.left(), rect.top(), rect.width() * 0.65, 36.0),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     caption.toUpper());

    painter.setPen(kText);
    painter.setFont(makeUiFont(18.0, QFont::Bold));
    painter.drawText(QRectF(rect.left(), rect.top() + 38.0, rect.width() * 0.65, 82.0),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     title);

    painter.setPen(kMuted);
    painter.setFont(makeUiFont(9.5));
    painter.drawText(QRectF(rect.left(), rect.top() + 126.0, rect.width() * 0.60, 42.0),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     subtitle);

    const QImage logoImage(QStringLiteral(":/Imagens/Logo.png"));
    if (!logoImage.isNull()) {
        const QImage scaled = logoImage.scaled(340, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        const qreal lx = rect.right() - scaled.width();
        const qreal ly = rect.top();
        painter.drawImage(QPointF(lx, ly), scaled);
    }

    painter.setPen(kMuted);
    painter.setFont(makeUiFont(8.5));
    painter.drawText(QRectF(rect.right() - 420.0, rect.top() + 126.0, 420.0, 42.0),
                     Qt::AlignRight | Qt::AlignVCenter,
                     QStringLiteral("www.upf.br/3dgemas"));

    painter.setPen(QPen(kBorder, 2.0));
    painter.drawLine(QPointF(rect.left(), rect.bottom()), QPointF(rect.right(), rect.bottom()));

    painter.restore();
}

void drawScaledLogo(QPainter& painter, const QString& path, const QPointF& pos, int maxW, int maxH)
{
    const QImage img(path);
    if (img.isNull()) {
        return;
    }
    const QImage scaled = img.scaled(maxW, maxH, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    const qreal yOffset = (maxH - scaled.height()) / 2.0;
    painter.drawImage(QPointF(pos.x(), pos.y() + yOffset), scaled);
}

void drawFooter(QPainter& painter, const QRectF& rect)
{
    painter.save();
    painter.setPen(QPen(kBorder, 2.0));
    painter.drawLine(QPointF(rect.left(), rect.top()), QPointF(rect.right(), rect.top()));

    painter.setPen(kMuted);
    painter.setFont(makeUiFont(7.5, QFont::Medium));
    painter.drawText(QRectF(rect.left(), rect.top() + 16.0, rect.width() * 0.45, 30.0),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     QStringLiteral("Executores:"));
    painter.drawText(QRectF(rect.left() + rect.width() * 0.45, rect.top() + 16.0, rect.width() * 0.55, 30.0),
                     Qt::AlignRight | Qt::AlignVCenter,
                     QStringLiteral("Apoio Financeiro: Edital MCT/SEBRAE/FINEP - MPEs - 07/2006"));

    const qreal logoY = rect.top() + 56.0;
    drawScaledLogo(painter, QStringLiteral(":/Imagens/upf.png"), QPointF(rect.left(), logoY), 140, 100);
    drawScaledLogo(painter, QStringLiteral(":/Imagens/ufrgs.png"), QPointF(rect.left() + 165, logoY), 165, 100);
    drawScaledLogo(painter, QStringLiteral(":/Imagens/ctp.png"), QPointF(rect.left() + 355, logoY), 140, 110);

    painter.setFont(makeUiFont(7.5));
    painter.drawText(QRectF(rect.left() + 510, logoY + 62, 320, 34),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     QStringLiteral("www.upf.br/ctpedras"));

    const qreal rightStart = rect.right() - 880.0;
    drawScaledLogo(painter, QStringLiteral(":/Imagens/sebrae.png"), QPointF(rightStart, logoY), 145, 85);
    drawScaledLogo(painter, QStringLiteral(":/Imagens/finep.png"), QPointF(rightStart + 175, logoY), 170, 85);
    drawScaledLogo(painter, QStringLiteral(":/Imagens/MCT.png"), QPointF(rightStart + 375, logoY), 310, 85);
    drawScaledLogo(painter, QStringLiteral(":/Imagens/cnpq.png"), QPointF(rightStart + 715, logoY), 160, 85);

    painter.restore();
}

void drawCutList(QPainter& painter, const QRectF& cardRect, const QString& title, QDomNode cutNode)
{
    drawCard(painter, cardRect);
    const qreal pad = 36.0;
    drawSectionTitle(painter, cardRect.left() + pad, cardRect.top() + pad, title);

    painter.save();
    painter.setFont(makeMonoFont(8.5));
    qreal y = cardRect.top() + pad + 58.0;
    const qreal rowH = 40.0;
    const qreal col1X = cardRect.left() + pad;
    const qreal col2X = col1X + 95.0;
    const qreal col3X = col2X + 140.0;
    const qreal col3W = cardRect.right() - pad - col3X;

    while (!cutNode.isNull() && y + rowH <= cardRect.bottom() - pad) {
        const QDomElement el = cutNode.toElement();
        const QString v1 = el.attribute(QStringLiteral("vertice1")).trimmed();
        const QString v2Raw = el.attribute(QStringLiteral("vertice2")).trimmed();
        const QString v2 = v2Raw.isEmpty() ? QString() : (v2Raw + QStringLiteral("°"));
        const QString v3 = el.attribute(QStringLiteral("vertice3")).trimmed();

        painter.setPen(kAccent);
        painter.setFont(makeMonoFont(8.5, QFont::Bold));
        painter.drawText(QRectF(col1X, y, 90.0, rowH), Qt::AlignLeft | Qt::AlignVCenter, v1);

        painter.setPen(kText);
        painter.setFont(makeMonoFont(8.5, QFont::Medium));
        painter.drawText(QRectF(col2X, y, 130.0, rowH), Qt::AlignLeft | Qt::AlignVCenter, v2);

        painter.setPen(kMuted);
        painter.setFont(makeMonoFont(8.5));
        painter.drawText(QRectF(col3X, y, col3W, rowH), Qt::AlignLeft | Qt::AlignVCenter, v3);

        y += rowH;
        cutNode = cutNode.nextSibling();
    }
    painter.restore();
}

} // namespace

void Diagram::generate(QString& modelName, const QString& filePath, QDomElement& root, QDomNode& child, QImage& img1, QImage& img2, QImage& img3, QImage& img4)
{
    QPrinter printer(QPrinter::HighResolution);

    QString projectName = root.attribute(QStringLiteral("Name")).trimmed();
    if (projectName.isEmpty()) {
        projectName = QStringLiteral("—");
    }

    QString outputFilePath = filePath;
    if (!outputFilePath.toLower().endsWith(QStringLiteral(".pdf"))) {
        outputFilePath += QStringLiteral(".pdf");
    }

    QFileInfo outputFile(outputFilePath);
    QDir outputDir = outputFile.absoluteDir();
    if (!outputDir.exists()) {
        if (!outputDir.mkpath(outputDir.absolutePath())) {
            QMessageBox::critical(nullptr, QStringLiteral("Erro"), QStringLiteral("Não foi possível criar a pasta de saída do diagrama: %1").arg(outputDir.absolutePath()));
            return;
        }
    }

    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(outputFilePath);
    printer.setCopyCount(1);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(QPageLayout::Portrait);
    printer.setPageMargins(QMarginsF(10.0, 10.0, 10.0, 10.0), QPageLayout::Millimeter);
    printer.setResolution(300);

    QPainter painter(&printer);
    if (!painter.isActive()) {
        QMessageBox::critical(nullptr, QStringLiteral("Erro"), QStringLiteral("Não foi possível iniciar o gerador de PDF para %1").arg(outputFilePath));
        return;
    }

    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    QDomDocument modelDoc;
    QDomElement modelRoot;
    const QString xmlPath = QApplication::applicationDirPath() + QStringLiteral("/Models/") + modelName + QLatin1Char('/') + modelName + QStringLiteral(".xml");
    QFile file(xmlPath);

    if (!file.open(QIODevice::ReadOnly | QFile::Text)) {
        QMessageBox::critical(nullptr, QStringLiteral("Critical Error"), QStringLiteral("Esta Gema ainda nao possui projeto de Lapidacao\nCannot open file XML %1").arg(xmlPath));
        return;
    }
    if (!modelDoc.setContent(&file)) {
        QMessageBox::critical(nullptr, QStringLiteral("Critical Error"), QStringLiteral("Erro no Projeto de lapidação\nParsing error for file XML %1").arg(xmlPath));
        file.close();
        return;
    }
    file.close();
    modelRoot = modelDoc.documentElement();

    const qreal pageW = painter.device()->width();
    const qreal pageH = painter.device()->height();
    const qreal gap = 28.0;
    const qreal colW = (pageW - gap) / 2.0;

    const QDomElement gemInfo = root.firstChild().firstChild().toElement();
    const QString owner = fmtText(gemInfo.text());
    const QString date = fmtText(root.firstChild().firstChild().nextSiblingElement(QStringLiteral("Date")).toElement().text());
    const QString gemId = fmtText(root.firstChild().firstChild().nextSiblingElement(QStringLiteral("GemIdentity")).toElement().text());
    const QString roughWeight = fmtNumber(root.firstChild().firstChild().nextSiblingElement(QStringLiteral("Weight")).toElement().text(), QStringLiteral("g"));

    const QString estWeight = fmtNumber(child.firstChild().toElement().text(), QStringLiteral("ct"));
    const QString yieldText = fmtNumber(child.firstChild().nextSiblingElement(QStringLiteral("Volume-Yield")).toElement().text(), QStringLiteral("%"), 1);

    const QDomNode modelSpecs = modelRoot.firstChild().firstChild().firstChild();
    const QString facetsText = fmtText(modelSpecs.nextSiblingElement(QStringLiteral("Facets")).toElement().text())
        + QStringLiteral(" + ")
        + fmtText(modelSpecs.nextSiblingElement(QStringLiteral("FacetsCintura")).toElement().text())
        + QStringLiteral(" (cintura)");
    const QString indexDivs = fmtText(modelSpecs.toElement().text()) + QStringLiteral(" divisões");
    const QString riText = fmtText(modelSpecs.nextSiblingElement(QStringLiteral("RI")).toElement().text());

    const QDomNode measures = child.firstChild().nextSiblingElement(QStringLiteral("Measures"));
    const QDomNode measuresFirst = measures.firstChild();

    // =========================================================================
    // Página 1 — Diagrama do Modelo de Lapidação
    // =========================================================================
    const QRectF headerRect(0.0, 0.0, pageW, 192.0);
    drawHeader(painter,
               headerRect,
               QStringLiteral("Diagrama de Lapidação"),
               modelName,
               QStringLiteral("Projeto %1  •  %2").arg(projectName, date));

    const QRectF diagramRect(0.0, 220.0, pageW, 1310.0);
    drawCard(painter, diagramRect);
    const QImage modelImage(QApplication::applicationDirPath() + QStringLiteral("/Models/") + modelName + QLatin1Char('/') + modelName + QStringLiteral(".png"));
    if (!modelImage.isNull()) {
        const QRectF imgArea = diagramRect.adjusted(48.0, 48.0, -48.0, -48.0);
        const QImage scaled = modelImage.scaled(qRound(imgArea.width()), qRound(imgArea.height()), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        const QPointF imgPos(imgArea.center().x() - scaled.width() / 2.0, imgArea.center().y() - scaled.height() / 2.0);
        painter.drawImage(imgPos, scaled);
    }

    const qreal infoTop = 1558.0;
    const qreal infoH = 524.0;
    const QRectF projectCard(0.0, infoTop, colW, infoH);
    const QRectF propCard(colW + gap, infoTop, colW, infoH);

    drawCard(painter, projectCard);
    drawSectionTitle(painter, projectCard.left() + 36.0, projectCard.top() + 32.0, QStringLiteral("Projeto de Lapidação"));
    {
        qreal y = projectCard.top() + 92.0;
        const qreal kw = projectCard.width() - 72.0;
        const qreal kx = projectCard.left() + 36.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Projeto"), projectName); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Data"), date); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Proprietário"), owner); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Modelo"), modelName); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Peso Estimado"), estWeight, true); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Aproveitamento"), yieldText, true); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Facetas"), facetsText); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Index"), indexDivs); y += 45.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("R.I."), riText, true);
    }

    drawCard(painter, propCard);
    drawSectionTitle(painter, propCard.left() + 36.0, propCard.top() + 32.0, QStringLiteral("Proporções"));
    {
        qreal y = propCard.top() + 92.0;
        const qreal kw = propCard.width() - 72.0;
        const qreal kx = propCard.left() + 36.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Altura (H)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("Total")).toElement().text(), QStringLiteral("mm")), true); y += 46.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Coroa (C)"), fmtNumber(measuresFirst.toElement().text(), QStringLiteral("mm")), true); y += 46.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Cintura (R)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("Girdle")).toElement().text(), QStringLiteral("mm")), true); y += 46.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Pavilhão (P)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("Pavilion")).toElement().text(), QStringLiteral("mm")), true); y += 58.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Lado (L1)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("GirdleL1")).toElement().text(), QStringLiteral("mm")), true); y += 46.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Mesa (M1)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("TableM1")).toElement().text(), QStringLiteral("mm")), true); y += 58.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Lado (L2)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("GirdleL2")).toElement().text(), QStringLiteral("mm")), true); y += 46.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Mesa (M2)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("TableM2")).toElement().text(), QStringLiteral("mm")), true);
    }

    const qreal cutsTop = 2110.0;
    const qreal footerTop = pageH - 180.0;
    const qreal cutsH = footerTop - cutsTop - 28.0;
    const QDomNode cutRoot = modelSpecs.nextSiblingElement(QStringLiteral("Cut")).firstChild();
    drawCutList(painter, QRectF(0.0, cutsTop, colW, cutsH), QStringLiteral("Pavilhão"), cutRoot.nextSiblingElement(QStringLiteral("Pavilion")).firstChild());
    drawCutList(painter, QRectF(colW + gap, cutsTop, colW, cutsH), QStringLiteral("Coroa"), cutRoot.nextSiblingElement(QStringLiteral("Crown")).firstChild());

    drawFooter(painter, QRectF(0.0, footerTop, pageW, 180.0));

    // =========================================================================
    // Página 2 — Diagrama da Pré-Forma
    // =========================================================================
    printer.newPage();

    drawHeader(painter,
               headerRect,
               QStringLiteral("Pré-forma"),
               modelName,
               QStringLiteral("Projeto %1  •  %2").arg(projectName, date));

    const qreal viewsTop = 220.0;
    const qreal viewsH = 2140.0;
    const qreal cellH = (viewsH - gap) / 2.0;

    const struct {
        QString label;
        const QImage* img;
        int col;
        int row;
    } viewCards[] = {
        { QStringLiteral("Frontal"), &img1, 0, 0 },
        { QStringLiteral("Superior"), &img2, 1, 0 },
        { QStringLiteral("Inferior"), &img3, 0, 1 },
        { QStringLiteral("Lateral"), &img4, 1, 1 },
    };

    for (const auto& vc : viewCards) {
        const QRectF cellRect(vc.col * (colW + gap), viewsTop + vc.row * (cellH + gap), colW, cellH);
        drawCard(painter, cellRect);
        painter.save();
        painter.setPen(kMuted);
        painter.setFont(makeUiFont(8.5, QFont::Bold));
        painter.drawText(QRectF(cellRect.left() + 32.0, cellRect.top() + 24.0, cellRect.width() - 64.0, 32.0),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         vc.label.toUpper());
        if (vc.img && !vc.img->isNull()) {
            const QRectF imgArea = cellRect.adjusted(36.0, 68.0, -36.0, -32.0);
            const QImage scaled = vc.img->scaled(qRound(imgArea.width()), qRound(imgArea.height()), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            const QPointF pos(imgArea.center().x() - scaled.width() / 2.0, imgArea.center().y() - scaled.height() / 2.0);
            painter.drawImage(pos, scaled);
        }
        painter.restore();
    }

    const qreal preInfoTop = viewsTop + viewsH + 28.0;
    const qreal preInfoH = footerTop - preInfoTop - 28.0;
    const QRectF preProjectCard(0.0, preInfoTop, colW, preInfoH);
    const QRectF prePropCard(colW + gap, preInfoTop, colW, preInfoH);

    const QDomNode preAngles = modelRoot.firstChild().firstChild().nextSiblingElement(QStringLiteral("MeasuresPreform"));
    const QString crownAngle = fmtNumber(preAngles.firstChild().toElement().text(), QStringLiteral("°"), 1);
    const QString pavilionAngle = fmtNumber(preAngles.firstChild().nextSiblingElement(QStringLiteral("AnglePavilion")).toElement().text(), QStringLiteral("°"), 1);

    drawCard(painter, preProjectCard);
    drawSectionTitle(painter, preProjectCard.left() + 36.0, preProjectCard.top() + 32.0, QStringLiteral("Pré-forma"));
    {
        qreal y = preProjectCard.top() + 88.0;
        const qreal kw = preProjectCard.width() - 72.0;
        const qreal kx = preProjectCard.left() + 36.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Projeto"), projectName); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Data"), date); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Proprietário"), owner); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Modelo"), modelName); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Identificação"), gemId); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Peso Gema Bruta"), roughWeight, true); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Ângulo Coroa"), crownAngle, true); y += 44.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Ângulo Pavilhão"), pavilionAngle, true);
    }

    const QDomNode preformMeasures = measuresFirst.nextSiblingElement(QStringLiteral("Preform")).firstChild();
    drawCard(painter, prePropCard);
    drawSectionTitle(painter, prePropCard.left() + 36.0, prePropCard.top() + 32.0, QStringLiteral("Proporções Pré-forma"));
    {
        qreal y = prePropCard.top() + 88.0;
        const qreal kw = prePropCard.width() - 72.0;
        const qreal kx = prePropCard.left() + 36.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Altura (H)"), fmtNumber(preformMeasures.nextSiblingElement(QStringLiteral("Total")).toElement().text(), QStringLiteral("mm")), true); y += 52.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Coroa (C)"), fmtNumber(preformMeasures.toElement().text(), QStringLiteral("mm")), true); y += 52.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Pavilhão (P)"), fmtNumber(preformMeasures.nextSiblingElement(QStringLiteral("Pavilion")).toElement().text(), QStringLiteral("mm")), true); y += 52.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Cintura (R)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("Girdle")).toElement().text(), QStringLiteral("mm")), true); y += 62.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Lado (L1)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("GirdleL1")).toElement().text(), QStringLiteral("mm")), true); y += 52.0;
        drawKeyValue(painter, kx, y, kw, QStringLiteral("Lado (L2)"), fmtNumber(measuresFirst.nextSiblingElement(QStringLiteral("GirdleL2")).toElement().text(), QStringLiteral("mm")), true);
    }

    drawFooter(painter, QRectF(0.0, footerTop, pageW, 180.0));

    painter.end();
}

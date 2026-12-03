#include "DataAnalyzeController.h"
#include "mainwindow.h"
#include "APLRead.h"
#include <QScopedValueRollback>

APL_LOGGING_CATEGORY(DATA_ANALYZE_LOG,        "DataAnalyzeLog")

#define LINE_LIST_INIT  "Normal"<<"Line1"<<"Line2"<<"Line3"<<"Dot1"<<"Dot2"<<"Dot3"<<"Mark1"<<"Mark2"<<"Mark3"
#define COLOR_LIST_INIT "Red"<<"Green"<<"Blue"<<"Magenta"<<"LawnGreen"<<"Pink"<<"DeepSkyBlue"<<"Orange"<<"DarkCyan"<<"Gold"

DataAnalyzeController::DataAnalyzeController()
{
    connect(MainWindow::getMainWindow(),  &MainWindow::treeWidgetAddItem, this, &DataAnalyzeController::_setTableList);
    connect(APLRead::getAPLRead(),  &APLRead::fileOpened, this, &DataAnalyzeController::init);
    connect(MainWindow::getMainWindow()->dialog(), &Dialog::gotCSVDir, this, &DataAnalyzeController::init);
    connect(this, &DataAnalyzeController::plotGraph, MainWindow::getMainWindow(),  &MainWindow::plotGraph);
    connect(this, &DataAnalyzeController::clearGraph, MainWindow::getMainWindow(),  &MainWindow::clearGraphNotTree);
    connect(this, &DataAnalyzeController::clear_alreadyPloted, MainWindow::getMainWindow(),  &MainWindow::clear_alreadyPloted);

    QList<int> list;
    MainWindow::getMainWindow()->ui().splitter->setSizes(list<<0<<1);

    init();
}

void DataAnalyzeController::init()
{
    _tableList.clear();
    _tableList1.clear();
    _tableList2.clear();
    _tableList3.clear();
    _tableList4.clear();
    _tableList5.clear();
    _tableList6.clear();
    _tableList7.clear();
    _tableList8.clear();
    _tableList9.clear();
    _tableList10.clear();
    MainWindow::getMainWindow()->requestTableList();

    _lineList.clear();
    _colorList.clear();
    _lineList  << LINE_LIST_INIT;
    _colorList << COLOR_LIST_INIT;
    _available_colorList = _colorList;

    for (int i = 0; i < MAX_LINE_NUM; i++) {
        _fieldList[i].clear();
        tables[i].clear();
        fields[i].clear();
        _visible[i] = false;
        _scale[i]   = 1.0;
        _offsetX[i] = 0;
        _offsetY[i] = 0.0;
        _style[i]   = 0;
        _color[i]   = 0;
    }

    {
        QScopedValueRollback<bool> guard(_updatingTables, true);
        emit tableList1Changed();
        emit tableList2Changed();
        emit tableList3Changed();
        emit tableList4Changed();
        emit tableList5Changed();
        emit tableList6Changed();
        emit tableList7Changed();
        emit tableList8Changed();
        emit tableList9Changed();
        emit tableList10Changed();
    }

    for (int i = 0; i < MAX_LINE_NUM; ++i) {
        _emitFieldListChanged(i);
        _emitVisibleChanged(i);
        _emitScaleChanged(i);
        _emitOffsetXChanged(i);
        _emitOffsetYChanged(i);
    }

    _update_colorList();
}

void DataAnalyzeController::hideAll()
{
    for (int i = 0; i < MAX_LINE_NUM; ++i) {
        if (_visible[i]) {
            _visible[i] = false;
            _emitVisibleChanged(i);
        }
    }
    _plot();
}

void DataAnalyzeController::_setTableList(QString table)
{
    if (!_tableList.contains(table)) {
        _tableList << table;
    }
    _tableList1  = _tableList;
    _tableList2  = _tableList;
    _tableList3  = _tableList;
    _tableList4  = _tableList;
    _tableList5  = _tableList;
    _tableList6  = _tableList;
    _tableList7  = _tableList;
    _tableList8  = _tableList;
    _tableList9  = _tableList;
    _tableList10 = _tableList;
}

bool DataAnalyzeController::_isNumber(QString n)
{
    bool ret = false;
    n.trimmed().toDouble(&ret);
    return ret;
}

void DataAnalyzeController::_update_colorList()
{
    _available_colorList = _colorList;
    for (int i = 0; i < MAX_LINE_NUM; i++) {
        if (_visible[i] && _color[i] >= 0 && _color[i] < _colorList.size() &&
            _available_colorList.contains(_colorList.at(_color[i]))) {
            _available_colorList.removeOne(_colorList.at(_color[i]));
        }
    }

    for (int i = 0; i < MAX_LINE_NUM; i++) {
        if (!_visible[i]) {
            switch (i) {
            case 0: emit colorList1Changed(); break;
            case 1: emit colorList2Changed(); break;
            case 2: emit colorList3Changed(); break;
            case 3: emit colorList4Changed(); break;
            case 4: emit colorList5Changed(); break;
            case 5: emit colorList6Changed(); break;
            case 6: emit colorList7Changed(); break;
            case 7: emit colorList8Changed(); break;
            case 8: emit colorList9Changed(); break;
            case 9: emit colorList10Changed(); break;
            }
        }
    }
}

void DataAnalyzeController::_update_hide_tables(QString table, uint8_t idx)
{
    if (table.isEmpty() || _updatingTables) return;

    QScopedValueRollback<bool> guard(_updatingTables, true);

    QStringList reordered = _tableList;
    const int pos = reordered.indexOf(table);
    if (pos > 0) {
        reordered.swapItemsAt(0, pos);
    }

    auto updateRow = [&reordered](QStringList& list, auto emitSignal) {
        if (list != reordered) {
            list = reordered;
            emitSignal();
        }
    };

    for (int i = static_cast<int>(idx) + 1; i < MAX_LINE_NUM; i++) {
        if (!_visible[i]) {
            switch (i) {
            case 0: updateRow(_tableList1,  [this]() { emit tableList1Changed();  }); break;
            case 1: updateRow(_tableList2,  [this]() { emit tableList2Changed();  }); break;
            case 2: updateRow(_tableList3,  [this]() { emit tableList3Changed();  }); break;
            case 3: updateRow(_tableList4,  [this]() { emit tableList4Changed();  }); break;
            case 4: updateRow(_tableList5,  [this]() { emit tableList5Changed();  }); break;
            case 5: updateRow(_tableList6,  [this]() { emit tableList6Changed();  }); break;
            case 6: updateRow(_tableList7,  [this]() { emit tableList7Changed();  }); break;
            case 7: updateRow(_tableList8,  [this]() { emit tableList8Changed();  }); break;
            case 8: updateRow(_tableList9,  [this]() { emit tableList9Changed();  }); break;
            case 9: updateRow(_tableList10, [this]() { emit tableList10Changed(); }); break;
            }
        }
    }
}

void DataAnalyzeController::_plot()
{
    QCustomPlot* customPlot = MainWindow::getMainWindow()->ui().customPlot;
    QList<int> list;

    MainWindow::getMainWindow()->ui().splitter->setSizes(list << 0 << 1);

    emit clearGraph();
    emit clear_alreadyPloted();

    _update_colorList();

    for (int i = 0; i < MAX_LINE_NUM; i++) {
        if (_visible[i] && !tables[i].isEmpty() && !fields[i].isEmpty()) {
            const int safeColor = (_color[i] >= 0 && _color[i] < _colorList.size()) ? _color[i] : 0;
            emit plotGraph(tables[i],
                           fields[i],
                           _offsetX[i],
                           _offsetY[i],
                           _scale[i],
                           _style[i],
                           safeColor,
                           _visible[i],
                           false);
        }
    }
    customPlot->replot();
}

void DataAnalyzeController::_emitVisibleChanged(int idx)
{
    switch (idx) {
    case 0: emit visible1Changed(); break;
    case 1: emit visible2Changed(); break;
    case 2: emit visible3Changed(); break;
    case 3: emit visible4Changed(); break;
    case 4: emit visible5Changed(); break;
    case 5: emit visible6Changed(); break;
    case 6: emit visible7Changed(); break;
    case 7: emit visible8Changed(); break;
    case 8: emit visible9Changed(); break;
    case 9: emit visible10Changed(); break;
    }
}

void DataAnalyzeController::_emitScaleChanged(int idx)
{
    switch (idx) {
    case 0: emit scale1Changed(); break;
    case 1: emit scale2Changed(); break;
    case 2: emit scale3Changed(); break;
    case 3: emit scale4Changed(); break;
    case 4: emit scale5Changed(); break;
    case 5: emit scale6Changed(); break;
    case 6: emit scale7Changed(); break;
    case 7: emit scale8Changed(); break;
    case 8: emit scale9Changed(); break;
    case 9: emit scale10Changed(); break;
    }
}

void DataAnalyzeController::_emitOffsetXChanged(int idx)
{
    switch (idx) {
    case 0: emit offsetX1Changed(); break;
    case 1: emit offsetX2Changed(); break;
    case 2: emit offsetX3Changed(); break;
    case 3: emit offsetX4Changed(); break;
    case 4: emit offsetX5Changed(); break;
    case 5: emit offsetX6Changed(); break;
    case 6: emit offsetX7Changed(); break;
    case 7: emit offsetX8Changed(); break;
    case 8: emit offsetX9Changed(); break;
    case 9: emit offsetX10Changed(); break;
    }
}

void DataAnalyzeController::_emitOffsetYChanged(int idx)
{
    switch (idx) {
    case 0: emit offsetY1Changed(); break;
    case 1: emit offsetY2Changed(); break;
    case 2: emit offsetY3Changed(); break;
    case 3: emit offsetY4Changed(); break;
    case 4: emit offsetY5Changed(); break;
    case 5: emit offsetY6Changed(); break;
    case 6: emit offsetY7Changed(); break;
    case 7: emit offsetY8Changed(); break;
    case 8: emit offsetY9Changed(); break;
    case 9: emit offsetY10Changed(); break;
    }
}

void DataAnalyzeController::_emitFieldListChanged(int idx)
{
    switch (idx) {
    case 0: emit fieldList1Changed(); break;
    case 1: emit fieldList2Changed(); break;
    case 2: emit fieldList3Changed(); break;
    case 3: emit fieldList4Changed(); break;
    case 4: emit fieldList5Changed(); break;
    case 5: emit fieldList6Changed(); break;
    case 6: emit fieldList7Changed(); break;
    case 7: emit fieldList8Changed(); break;
    case 8: emit fieldList9Changed(); break;
    case 9: emit fieldList10Changed(); break;
    }
}

void DataAnalyzeController::_setFieldListRow(int idx, const QString& table)
{
    if (idx < 0 || idx >= MAX_LINE_NUM) return;

    tables[idx] = table;
    if (table.isEmpty()) {
        _fieldList[idx].clear();
        _emitFieldListChanged(idx);
        return;
    }

    /* 树按“基名→实例号→字段”分组显示后，字段列表按真实表名统一获取 */
    MainWindow* mainWin = MainWindow::getMainWindow();
    _fieldList[idx] = mainWin ? mainWin->getFieldList(table) : QStringList();
    _emitFieldListChanged(idx);
    if (!_updatingTables) {
        _update_hide_tables(table, static_cast<uint8_t>(idx));
    }
}

void DataAnalyzeController::_setFieldRow(int idx, const QString& field)
{
    fields[idx] = field;
    if (!field.isEmpty() && field.compare("TimeUS") != 0 && field.compare("TimeMS") != 0) {
        if (!_visible[idx]) {
            _visible[idx] = true;
            _emitVisibleChanged(idx);
        }
    }
    if (_visible[idx]) {
        _plot();
    }
}

void DataAnalyzeController::_setScaleRow(int idx, const QString& scale)
{
    if (!_isNumber(scale)) return;

    const double newScale = scale.trimmed().toDouble();
    if (qFuzzyCompare(_scale[idx] + 1.0, newScale + 1.0)) {
        return;
    }
    _scale[idx] = newScale;
    _emitScaleChanged(idx);
    if (_visible[idx]) {
        _plot();
    }
}

void DataAnalyzeController::_setOffsetXRow(int idx, const QString& offset)
{
    if (!_isNumber(offset)) return;

    const int newOffset = static_cast<int>(offset.trimmed().toDouble());
    if (_offsetX[idx] == newOffset) {
        return;
    }
    _offsetX[idx] = newOffset;
    _emitOffsetXChanged(idx);
    if (_visible[idx]) {
        _plot();
    }
}

void DataAnalyzeController::_setOffsetYRow(int idx, const QString& offset)
{
    if (!_isNumber(offset)) return;

    const double newOffset = offset.trimmed().toDouble();
    if (qFuzzyCompare(_offsetY[idx] + 1.0, newOffset + 1.0)) {
        return;
    }
    _offsetY[idx] = newOffset;
    _emitOffsetYChanged(idx);
    if (_visible[idx]) {
        _plot();
    }
}

void DataAnalyzeController::_setVisibleRow(int idx, bool visible)
{
    if (_visible[idx] == visible) {
        return;
    }
    _visible[idx] = visible;
    _emitVisibleChanged(idx);
    _plot();
}

void DataAnalyzeController::_setLineStyleRow(int idx, int style)
{
    if (_style[idx] == style) {
        return;
    }
    _style[idx] = style;
    if (_visible[idx]) {
        _plot();
    }
}

void DataAnalyzeController::_setLineColorRow(int idx, const QString& color)
{
    const int colorIdx = _colorList.indexOf(color);
    if (colorIdx < 0) {
        return;
    }
    if (_color[idx] == colorIdx) {
        return;
    }
    _color[idx] = colorIdx;
    if (_visible[idx]) {
        _plot();
    }
}

// Row 1..10 wrappers (preserve exact QML API)
#define DEFINE_ROW_METHODS(N, IDX) \
void DataAnalyzeController::setFieldList##N(QString table) { _setFieldListRow(IDX, table); } \
void DataAnalyzeController::setField##N(QString field)     { _setFieldRow(IDX, field); } \
void DataAnalyzeController::setScale##N(QString scale)     { _setScaleRow(IDX, scale); } \
void DataAnalyzeController::setOffsetX##N(QString offset)  { _setOffsetXRow(IDX, offset); } \
void DataAnalyzeController::setOffsetY##N(QString offset)  { _setOffsetYRow(IDX, offset); } \
void DataAnalyzeController::setVisible##N(bool visible)    { _setVisibleRow(IDX, visible); } \
void DataAnalyzeController::setLineStyle##N(int style)     { _setLineStyleRow(IDX, style); } \
void DataAnalyzeController::setLineColor##N(QString color) { _setLineColorRow(IDX, color); }

DEFINE_ROW_METHODS(1, 0)
DEFINE_ROW_METHODS(2, 1)
DEFINE_ROW_METHODS(3, 2)
DEFINE_ROW_METHODS(4, 3)
DEFINE_ROW_METHODS(5, 4)
DEFINE_ROW_METHODS(6, 5)
DEFINE_ROW_METHODS(7, 6)
DEFINE_ROW_METHODS(8, 7)
DEFINE_ROW_METHODS(9, 8)
DEFINE_ROW_METHODS(10, 9)

#undef DEFINE_ROW_METHODS

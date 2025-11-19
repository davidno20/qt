#ifndef CELL_TEXT_H
#define CELL_TEXT_H



#include <QWidget>
#include<QStandardItemModel>



namespace Ui {
class Cell_text;
}

class Cell_text : public QWidget
{
    Q_OBJECT

public:
    explicit Cell_text(QWidget *parent = nullptr);
    ~Cell_text();
    static QStringList datalist_1;
    static QStringList datalist_2;
    static QStringList datalist_3;
    static QStringList datalist_4;
    static QStringList datalist_5;
    static QStringList datalist_6;
    static QStringList datalist_7;
    static QStringList datalist_8;
    static QStringList datalist_9;
    static QStringList datalist_10;
    static QStringList datalist_11;
    static QStringList datalist_12;
    static QStringList datalist_13;
    static QStringList datalist_14;
    static QStringList datalist_15;
    static QStringList datalist_16;
    static QStringList datalist_17;
    static QStringList datalist_18;
    static QStringList datalist_19;
    static QStringList datalist_20;
    static QVector<double> vec_s;
    static QVector<double> vec_1, vec_2, vec_3, vec_4, vec_5, vec_6, vec_7, vec_8;
    static QVector<double> vec_9, vec_10, vec_11, vec_12, vec_13, vec_14, vec_15, vec_16;

    static QVector<double> offset_1, offset_2, offset_3, offset_4, offset_5, offset_6, offset_7, offset_8;
    static QVector<double> offset_9, offset_10, offset_11, offset_12, offset_13, offset_14, offset_15, offset_16;
    float phase = 128;


    double angleInitialValue(QVector<double>& vec);
    void calculateOffset(QVector<double>& vec, QVector<double>& offset, double preVal);
    void pipeline2DVisualisation();
    void adjustData(QVector<double>& vec_s, QVector<double>& offset, float phase);

public slots:
    void imputData();
    void dealData();

private:
    Ui::Cell_text *ui;
    QStandardItemModel m_model;
};

#endif // CELL_TEXT_H

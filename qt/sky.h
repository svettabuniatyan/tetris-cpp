#pragma once
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <cmath>

namespace Neon {
inline void heart(QPainter& p,int x,int y,int unit) {
    const int rows[]={54,127,127,62,28,8};
    for(int r=0;r<6;++r)
        for(int c=0;c<7;++c)
            if(rows[r] & (64>>c))
                p.fillRect(x+c*unit,y+r*unit,unit,unit,
                    QColor(c==1 && r==1 ? "#fff0f8" : "#ff639f"));
}

inline void spark(QPainter& p,int x,int y,int r) {
    p.save();
    p.translate(x,y);
    QPainterPath path;
    path.moveTo(0,-r);
    path.quadTo(1,-1,r,0);
    path.quadTo(1,1,0,r);
    path.quadTo(-1,1,-r,0);
    path.quadTo(-1,-1,0,-r);
    p.fillPath(path,QColor("#ffdaec"));
    p.restore();
}

// Cache the wireframe so a falling piece never has to rebuild the landscape.
class Screen : public QWidget {
    QPixmap background;
    bool menu;
public:
    explicit Screen(bool isMenu):menu(isMenu) {}
protected:
    void paintEvent(QPaintEvent*) override {
        if(background.size()!=size()) {
            background=QPixmap(size());
            background.fill(QColor("#090408"));
            QPainter p(&background);
            p.setRenderHint(QPainter::Antialiasing);
            int w=width(),h=height();
            QRadialGradient glow(w*.5,h*.28,w*.72);
            glow.setColorAt(0,QColor("#411327"));
            glow.setColorAt(1,QColor("#090408"));
            p.fillRect(rect(),glow);
            for(int i=1;i<=145;++i) {
                int x=(i*3931%997)*w/997,y=(i*i*37%1009)*h/1009;
                if(i%13==0) spark(p,x,y,4+i%6);
                else p.fillRect(x,y,2,2,QColor(255,186,222,50+i%140));
            }
            p.setPen(QPen(QColor(255,103,167,menu?105:42),1));
            auto point=[&](double u,double v) {
                double edge=std::pow(std::abs(2*u-1),2);
                double wave=.09*std::sin(8*u+5*v)+.06*std::cos(11*u-3*v);
                return QPointF(w*u,h*(.81+.53*v+wave-edge*.35*(1-v)));
            };
            for(int j=0;j<=32;++j) {
                QPainterPath line;
                line.moveTo(point(0,j/32.));
                for(int i=1;i<=160;++i) line.lineTo(point(i/160.,j/32.));
                p.drawPath(line);
            }
            for(int i=0;i<=56;++i) {
                QPainterPath line;
                line.moveTo(point(i/56.,0));
                for(int j=1;j<=40;++j) line.lineTo(point(i/56.,j/40.));
                p.drawPath(line);
            }
            if(menu) {
                for(int i=0;i<3;++i) heart(p,32+i*30,30,3);
                p.setPen(QPen(QColor("#ffb8d4"),2));
                p.drawRect(w-76,31,40,16);
                p.fillRect(w-33,35,3,8,QColor("#ffb8d4"));
                for(int i=0;i<4;++i) p.fillRect(w-72+9*i,35,6,8,QColor("#ffb8d4"));
            }
            for(int k=12;k>=2;k-=2) {
                p.setPen(QPen(QColor(255,76,145,12),k));
                p.drawRoundedRect(rect().adjusted(12,12,-13,-13),14,14);
            }
            p.setPen(QPen(QColor("#ff94bc"),1.5));
            p.drawRoundedRect(rect().adjusted(12,12,-13,-13),14,14);
        }
        QPainter(this).drawPixmap(0,0,background);
    }
};

class Logo : public QWidget {
public:
    Logo() { setFixedHeight(172); }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(width()/2.,0);
        p.setPen(QColor("#ffb6d4"));
        QFont f("Consolas"); f.setPixelSize(15); f.setBold(true); p.setFont(f);
        p.drawText(QRect(-210,0,420,25),Qt::AlignCenter,">_  W E L C O M E");
        const int letters[6][7]={
            {31,31,4,4,4,4,4},{31,16,16,30,16,16,31},
            {31,31,4,4,4,4,4},{30,17,17,30,20,18,17},
            {31,4,4,4,4,4,31},{15,16,16,14,1,1,30}
        };
        p.save();
        p.translate(-241,38);
        p.shear(-.13,0);
        for(int depth=9;depth>=0;--depth)
            for(int i=0;i<6;++i)
                for(int r=0;r<7;++r)
                    for(int c=0;c<5;++c)
                        if(letters[i][r] & (16>>c))
                            p.fillRect((i*6+c)*14,r*12+depth,14,12,
                                depth ? QColor(182-depth*6,46,99) : QColor(255,219-r*13,235-r*6));
        for(int y=0;y<84;y+=4) p.fillRect(0,y,490,1,QColor(45,0,20,28));
        p.restore();
        heart(p,-14,144,4);
        spark(p,-49,156,10); spark(p,49,156,10);
        spark(p,-244,39,14); spark(p,237,118,13);
    }
};
}

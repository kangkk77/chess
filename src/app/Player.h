//负责人: 成员B                                                                                                                                                                                                                         
#pragma once

#include <QObject>
#include <QString>
#include "core/Types.h"

class Player : public QObject {
    Q_OBJECT

    public:
        Player(Side side, const QString& name, QObject* parent = nullptr);
        ~Player() override = default;

        Side side() const;
        const QString& name() const;

        void setName(const QString& name);

        virtual void startTurn() = 0;
        virtual void cancelTurn() = 0;

        virtual bool acceptsBoardInput() const = 0;

    signals:
        void moveChosen(const Move& move);
    
    private:
        Side side_;
        QString name_;
};

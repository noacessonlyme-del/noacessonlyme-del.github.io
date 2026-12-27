// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
// Runs AutoPair against a fake PS5 ELF loader on this computer
#include "autopair.h"
#include <QCoreApplication>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <cstdio>

static int failures = 0;
static void check(const char *name, bool ok) { printf("%s %s\n", ok ? "ok  " : "FAIL", name); fflush(stdout); failures += !ok; }

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    const QByteArray payload(112000, 'x');
    const QString start = "[LinkDev-headless] starting a562a61\n";
    const QString id = "[LinkDev-headless] PSN Account-ID: AbCd+f/h1jk=\n", pin = "[LinkDev-headless] Remote Play PIN: 01234567\n";
    using AutoPair::Status;

    // reply == "-": say nothing and close
    auto run = [&](const QString &reply, bool listen, bool silent = false) {
        QTcpServer server; server.listen(QHostAddress::LocalHost); quint16 port = server.serverPort();
        qint64 got = 0;
        QObject::connect(&server, &QTcpServer::newConnection, [&]() {
            QTcpSocket *s = server.nextPendingConnection();
            QObject::connect(s, &QTcpSocket::readyRead, s, [&, s]() {
                got += s->readAll().size();
                if(got != payload.size() || silent) return;
                // In pieces, as over a real network
                const QByteArray r = reply.toUtf8(); const int half = r.size() / 2;
                s->write(r.left(half)); s->flush();
                QTimer::singleShot(80, s, [s, r, half]() { s->write(r.mid(half)); s->disconnectFromHost(); });
            });
        });
        if(!listen) server.close();
        AutoPair::Result result; int calls = 0;
        AutoPair::Start(&app, "127.0.0.1", port, payload, [&](const AutoPair::Result &r) { result = r; calls++; QTimer::singleShot(300, &app, &QCoreApplication::quit); }, 5000, 1500);
        QTimer::singleShot(15000, &app, &QCoreApplication::quit);
        app.exec();
        check("answers once", calls == 1);
        return result;
    };
    auto r = run(start + id + pin + "[LinkDev-headless] Pair in chiaki-ng within five minutes\n", true);
    check("code", r.status == Status::Code && r.account_id == "AbCd+f/h1jk=" && r.pin == "01234567");
    r = run(start + "[LinkDev-headless] PSN Account-ID: AAAAAAAAAAA=\n" + pin, true); check("not activated", r.status == Status::NotActivated);
    r = run(start + "[LinkDev-headless] PIN generation failed: 0x80fc1000\n", true); check("failed", r.status == Status::Failed && r.output.contains("0x80fc1000"));
    r = run("", true, true); check("silent", r.status == Status::Failed);
    r = run("", false); check("no loader", r.status == Status::NoLoader);
    return failures ? 1 : 0;
}

<div align="center">

# FlyBox

### A desktop workspace for products, customers, and delivery operations

**FlyBox** brings day-to-day product and delivery management into one Qt desktop application, with connected customer, supplier, billing, and service-request workflows.

<br />

![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-Widgets%20%7C%20QML-41CD52?logo=qt&logoColor=white)
![Build](https://img.shields.io/badge/Build-qmake-007ACC?logo=qt&logoColor=white)

<br />

[Explore the repository](https://github.com/fekikarim/flybox) ·
[Meet the team](#the-team) ·
[Get started](#getting-started)

</div>

---

## Contents

- [Overview](#overview)
- [What you can do](#what-you-can-do)
- [Technology](#technology)
- [Getting started](#getting-started)
- [Configuration](#configuration)
- [Project map](#project-map)
- [The team](#the-team)

## Overview

FlyBox is a C++ desktop application built with Qt Widgets and QML. It provides a shared interface for managing product records and the people and processes around them: suppliers, customers, delivery staff, billing, and customer service requests.

The application also brings together supporting tools used by the project, including charts, address and map views, barcode/QR components, serial communication with Arduino, and email/SMS workflows.

## What you can do

| Area | Capabilities |
| --- | --- |
| **Products & inventory** | Maintain product records, organize categories, associate suppliers, search the catalog, and review product statistics. |
| **Customers & suppliers** | Create and update contact records, search entries, and manage customer billing information. |
| **Delivery operations** | Maintain delivery staff records and use the application's address and map views. |
| **Service requests** | Track customer reclamations and review related statistics. |
| **Communication** | Use the built-in email and SMS workflows for customer communication. |
| **Connected tools** | Includes Qt Charts, QML/Qt Location, Arduino serial communication, and barcode/QR-related code backed by the included QZXing component. |
| **Interface** | Qt Widgets interface with bundled light and dark styles. |

## Technology

- **C++11** and **Qt**
- **qmake** project: [`tryIntegration.pro`](./tryIntegration.pro)
- Qt modules used by the project: Core, Gui, Widgets, Sql, Charts, SerialPort, PrintSupport, QuickWidgets, and Location
- **QODBC** through Qt SQL for the database connection
- **QZXing** source included under [`QZXing/`](./QZXing/)
- Python bridge script at [`scripts/mail_for_qt.py`](./scripts/mail_for_qt.py)

## Getting started

### Prerequisites

1. A Qt installation with the modules listed above and a compatible C++11 toolchain.
2. Qt's **QODBC SQL driver** and a matching system ODBC driver for the database you use.
3. A database initialized with the schema expected by the application. This repository does not currently include a database schema or migration script.
4. **Python 3** available as `python` on `PATH` for the messaging bridge. Install its `requests` dependency:

   ```sh
   python3 -m pip install requests
   ```

### Build with Qt Creator

1. Clone the repository and open [`tryIntegration.pro`](./tryIntegration.pro) in Qt Creator.
2. Select a Qt kit with the required modules and configure a local QODBC database connection (see [Configuration](#configuration)).
3. Build and run the project from Qt Creator.

### Build from a terminal

From the repository root, with qmake and a compatible make tool available:

```sh
qmake tryIntegration.pro
make
```

The executable is produced in the build location selected by qmake or your Qt Creator kit.

## Configuration

### Database

The application opens its QODBC connection during startup. Set up a compatible database and configure the connection for your development environment before running the application. The current connection setup is in [`database.cpp`](./database.cpp); use local-only credentials and do not commit real passwords or production connection details. Database schema creation is not automated by this repository.

### SMS

SMS credentials and sender number are read from the process environment. Set these variables before launching FlyBox:

```sh
export TWILIO_ACCOUNT_SID="your-account-sid"
export TWILIO_AUTH_TOKEN="your-auth-token"
export TWILIO_FROM_NUMBER="your-twilio-sender-number"
```

If any value is missing, the SMS workflow reports that configuration is incomplete. Keep real credentials out of source control and rotate any credential that has been exposed.

### Generated runtime files

Messaging creates `jsonfile.json` in the application's working directory and copies the bundled Python bridge to the application directory. The root-level generated JSON and script are ignored by Git; do not force-add runtime files that contain credentials or personal data.

## Project map

| Path | Purpose |
| --- | --- |
| [`mainwindow.cpp`](./mainwindow.cpp), [`mainwindow.h`](./mainwindow.h), [`mainwindow.ui`](./mainwindow.ui) | Main window, application workflows, and Qt Designer interface |
| [`database.cpp`](./database.cpp), [`database.h`](./database.h) | Qt SQL / QODBC access and data-management operations |
| [`arduino.cpp`](./arduino.cpp), [`arduino.h`](./arduino.h) | Arduino serial-port integration |
| [`mailing.cpp`](./mailing.cpp), [`smsing.cpp`](./smsing.cpp) | Email and SMS workflows |
| [`scripts/mail_for_qt.py`](./scripts/mail_for_qt.py) | Python messaging bridge |
| [`qml/QmlMap.qml`](./qml/QmlMap.qml) | QML map view |
| [`code128.cpp`](./code128.cpp), [`QZXing/`](./QZXing/) | Barcode and QR-related components |
| [`styles/`](./styles/) | Bundled light and dark stylesheets |
| [`resource.qrc`](./resource.qrc) | Compiled-in icons, styles, scripts, and QML resources |

## The team

FlyBox is built by **Karim Feki** with teammate **Nesrine Derouiche**.

| Contributor | GitHub | Portfolio |
| --- | --- | --- |
| **Karim Feki** | [@fekikarim](https://github.com/fekikarim) | [karimfeki.pages.dev](https://karimfeki.pages.dev) |
| **Nesrine Derouiche** | [@nesrine-derouiche](https://github.com/nesrine-derouiche) | [nesrine-derouiche.pages.dev](https://nesrine-derouiche.pages.dev) |

---

<div align="center">

Made with Qt by [Karim Feki](https://github.com/fekikarim) and [Nesrine Derouiche](https://github.com/nesrine-derouiche).

</div>

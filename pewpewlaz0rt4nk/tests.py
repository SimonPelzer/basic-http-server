#!/usr/bin/python
# -*- coding: utf-8 -*-
#
# This script makes a HTTP request to a specific server and compares
# responses with user-defined expected responses.
from __future__ import unicode_literals

import sys

from pewpewlaz0rt4nk import (
    Beam,
    Laz0rCannon,
)

__version__ = '2.0.0'

# Set host and port.
# Read the target IP address and port from the command line arguments.
# If there are no command line arguments, use the following default values.
host = '127.0.0.1'
port = 31337

# Overwrite host and port (if specified)
if len(sys.argv) == 3:
    _, host, port = sys.argv
    port = int(port)

# Initialise Laz0rCannon
cannon = Laz0rCannon(host=host, port=port)

# Laz0r Beams (Tests to fire against the server).
cannon += Beam(
    description='Groß- und Kleinbuchstaben abwechselnd in Host-Header',
    request='GET /index.html HTTP/1.1\r\nhOsT: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200']
)

cannon += Beam(
    description='Ungültiges Http-Verb "POST"',
    request='POST /index.html HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 501']
)

cannon += Beam(
    description='GET in Kleinbuchstaben',
    request='get /index.html HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 501']
)

cannon += Beam(
    description='Keine Ressource angegeben',
    request='GET  HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='Nur Slash als Ressource angegeben',
    request='GET / HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Keine Http-Version angegeben',
    request='GET /\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='Anfordern der Indexseite',
    request='GET /index.html HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern der Bildressource TUX1.PNG',
    request='GET /images/TUX1.PNG HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer Datei mit Leerzeichen im Namen',
    request='GET /images/ein%20leerzeichen.png HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer nicht existierenden Datei',
    request='GET /images/not_existing.png HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 404 Not Found']
)

cannon += Beam(
    description='Anfordern einer JavaScript-Datei',
    request='GET /js/javascript.js HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer nicht existierenden JavaScript-Datei',
    request='GET /js/not_existing.js HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 404 Not Found']
)

cannon += Beam(
    description='Anfordern einer Datei aus dem externen Ordner',
    request='GET /index.html HTTP/1.1\r\nHost: extern\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer Datei aus dem internen Ordner (nicht erlaubt)',
    request='GET /index.html HTTP/1.1\r\nHost: intern\r\n\r\n',
    response=['HTTP/1.1 401 Unauthorized']
)

cannon += Beam(
    description='Anfordern einer nicht vorhandenen Datei im Bilderordner',
    request='GET /images/not_existing.jpg HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 404 Not Found']
)

cannon += Beam(
    description='Anfordern einer Datei mit fehlerhaftem Pfad',
    request='GET /images/../../../not_existing.jpg HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 403 Forbidden']
)

cannon += Beam(
    description='Anfordern einer Datei mit einer ungültigen HTTP-Version',
    request='GET /index.html HTTP/1.5\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 503']
)

cannon += Beam(
    description='Anfordern einer Datei mit einem nicht unterstützten HTTP-Verb',
    request='DELETE /index.html HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 501 Not Implemented']
)

# Test: Anfordern einer Datei mit einem falsch geschriebenen Header
cannon += Beam(
    description='Anfordern einer Datei mit einem falsch geschriebenen Header',
    request='GET /index.html HTTP/1.1\r\nhOsT: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer Datei mit einer leeren Anfrage',
    request='\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='Anfordern einer Datei mit einem fehlenden Host-Header',
    request='GET /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Anfordern einer Datei mit einer nicht unterstützten HTTP-Version',
    request='GET /index.html HTTP/2.0\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 503 HTTP Version Not Supported']
)

cannon += Beam(
    description='Gültiges Request mit Host und Port',
    request='GET /index.html HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Indexseite',
    request='GET /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Gültiges Request zu /debug',
    request='GET /debug HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Groß- und Kleinbuchstaben abwechselnd in Host-Header',
    request='GET /index.html HTTP/1.1\r\nhOsT: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 200 OK']
)

cannon += Beam(
    description='Groß- und Kleinbuchstaben abwechselnd in Host-Header und viele Leerzeichen',
    request='GET /index.html HTTP/1.1\r\nHOSt:       {host}:Invalid-port: \r\n\r\n',
    response=['HTTP/1.1 200']
)

cannon += Beam(
    description='Fehlendes Leerzeichen in der Request',
    request='GET/index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Fehlendes Leerzeichen in der Request und keine HTTP Version',
    request='GET/index.html\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Fehlendes Leerzeichen vor HTTP Version',
    request='GET /index.htmlHTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Fehlendes Leerzeichen vor HTTP Version und nicht der 1.1 HTTP Version',
    request='GET /index.htmlHTTP/1.0\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Fehlendes zweite Space in der Request',
    request='GET /index.htmlHTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Nicht unterstützt HTTP 2 Version',
    request='GET /index.html HTTP/2\r\n\r\n',
    response=['HTTP/1.1 503']
)

cannon += Beam(
    description='Ein Leerzeichen mehr nach method',
    request='GET  /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Ein Leerzeichen mehr vor HTTP Version',
    request='GET /index.html  HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Ohne seite oder HTTP Version (nur mit zwei /)',
    request='GET / /\r\n\r\n',
    response=['HTTP/1.1 503']
)

cannon += Beam(
    description='Ohne seite oder HTTP Version (nur mit /)',
    request='GET /\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Ohne seite oder HTTP Version (ohne /)',
    request='GET\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

### 501 Not Implemented ###

cannon += Beam(
    description='Valide Request mit nicht unterstützter Method POST',
    request='POST /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 501 Not Implemented']
)

cannon += Beam(
    description='Valide Request mit nicht unterstützter Method HEAD',
    request='HEAD /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 501 Not Implemented']
)

cannon += Beam(
    description='Valide Request mit nicht unterstützter Method PUT',
    request='PUT /index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 501 Not Implemented']
)

### 403 Forbidden ###

cannon += Beam(
    description='Navigieren zu einem oberen Ordner, was nicht erlaubt ist',
    request='GET /../index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 403 Forbidden']
)

cannon += Beam(
    description='Navigieren zu /intern/index.html',
    request='GET /../intern/index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 403 Forbidden']
)

cannon += Beam(
    description='Ressource ohne /',
    request='GET index.html HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Anfrage an gesperrte Ressource',
    request='GET /../../ HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 403']
)

cannon += Beam(
    description='Anfrage außerhalb DOC_Root auf existierende Datei',
    request='GET /../CMakeLists.txt HTTP/1.1\r\nHost: {host}:{port}\r\n\r\n',
    response=['HTTP/1.1 403']
)

cannon += Beam(
    description='Ohne seite, HTTP Version oder / mit zwei Leerzeichen',
    request='GET  \r\n\r\n',
    response=['HTTP/1.1 400 ']
)

cannon += Beam(
    description='Ressource ruft existierenden Ordner auf',
    request='GET /images HTTP/1.1\r\n\r\n',
    response=['HTTP/1.1 403']  # Annahme: Verzeichnis-Listing deaktiviert
)

cannon += Beam(
    description='Authentication Header: existierender Nutzername, falsches Passwort (test:test)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: nicht existierender Nutzername, gültiges Passwort (test2:testtest)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDI6dGVzdHRlc3Q=\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: nicht existierender Nutzername, falsches Passwort (test2:test2test2)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDI6dGVzdDJ0ZXN0Mg==\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: nonsense ohne Doppelpunkt-Trennung (totalnonse)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dG90YWxub25zZQ==\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: ungültige Daten, nicht existente Ressource (test2:test2test2)',
    request='GET /nicht_existent HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDI6dGVzdDJ0ZXN0Mg==\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: gültige Daten (test:testtest)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 200']
)

cannon += Beam(
    description='Authentication Header: gültige Daten (test1:test1test1)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDE6dGVzdDF0ZXN0MQ==\r\n\r\n',
    response=['HTTP/1.1 200']
)

cannon += Beam(
    description='Authentication Header: gültige Daten, nicht existente Ressource (test1:test1test1)',
    request='GET /nicht_existent HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDE6dGVzdDF0ZXN0MQ==\r\n\r\n',
    response=['HTTP/1.1 404']
)

cannon += Beam(
    description='Authentication Header: nicht decode-bare Zugangsdaten, Daten, existente Ressource',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDE6dGghkulziguhpgjiofhVzdDF0ZXN0MQ==\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentication Header: nicht decode-bare Zugangsdaten, Daten, nicht-existente Ressource',
    request='GET /nicht-existent HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDE6dGghkulziguhpgjiofhVzdDF0ZXN0MQ==\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='/debug bei gesetztem Authentication Header: gültige Daten (test:testtest)',
    request='GET /debug HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 200'] # Ob Debug-Seite ausgegeben wird, darf nur von Ressource abhängen
)

cannon += Beam(
    description='/debug bei gesetztem Authentication Header: ungültige Daten (test2:test2test2)',
    request='GET /debug HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDI6dGVzdDJ0ZXN0Mg==\r\n\r\n',
    response=['HTTP/1.1 200'] # Ob Debug-Seite ausgegeben wird, darf nur von Ressource abhängen
)

cannon += Beam(
    description='Kein Authentisierungsstring',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic \r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='Kein Basic im Authentisierungsstring (gültige Daten)',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='Authentisierungsstring fängt mit einem ‚:’ an',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic OnRlc3Q6dGVzdHRlc3Q=\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentisierungsstring hört mit einem ‚:’ auf',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDo=\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentisierungsstring hat mehrere ‚:’',  # momentan wird am ersten Doppelpunkt getrennt
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGU6c3Q6ZmRzOmZk\r\n\r\n',
    response=['HTTP/1.1 401']
)

cannon += Beam(
    description='Authentisierungsstring mit Host=intern',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 200']
)

cannon += Beam(
    description='mehrere Slash + index.html als Ressource ',
    request='GET /////////index.html HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='mehrere Slash als Ressource ',
    request='GET ///////// HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==\r\n\r\n',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='fehlendes \r\n\r\n am Ende des Requests ist ungültig',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==',
    response=['HTTP/1.1 400']
)

cannon += Beam(
    description='\r\n\r\n muss als abschließendes Zeichenpaar im Request interpretiert werden, alles danach wird ignoriert',
    request='GET / HTTP/1.1\r\nHost: intern:31337\r\n\r\nAuthorization: Basic dGVzdDp0ZXN0dGVzdA==',
    response=['HTTP/1.1 401']
)



# Pew pew!
cannon.pewpew()

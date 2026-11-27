-- =========================================================
--  SISTEMA DI GESTIONE DELLE SPESE PERSONALI E DEL BUDGET
--  Script SQL (MySQL)
--  Esecuzione:  mysql -u root -p < sql/database.sql
-- =========================================================

DROP DATABASE IF EXISTS spese_db;
CREATE DATABASE spese_db CHARACTER SET utf8mb4;

CREATE USER IF NOT EXISTS 'spese_user'@'localhost' IDENTIFIED BY 'spese_pwd';
GRANT ALL PRIVILEGES ON spese_db.* TO 'spese_user'@'localhost';

USE spese_db;

-- ---------------------------------------------------------
-- a) CREAZIONE DELLE TABELLE
-- ---------------------------------------------------------

CREATE TABLE categorie (
    id    INT AUTO_INCREMENT PRIMARY KEY,
    nome  VARCHAR(50) NOT NULL UNIQUE
) ENGINE = InnoDB;

CREATE TABLE spese (
    id            INT AUTO_INCREMENT PRIMARY KEY,
    data          DATE          NOT NULL,
    importo       DECIMAL(10,2) NOT NULL,
    categoria_id  INT           NOT NULL,
    descrizione   VARCHAR(255),
    CHECK (importo > 0),
    FOREIGN KEY (categoria_id) REFERENCES categorie(id)
) ENGINE = InnoDB;

CREATE TABLE budget (
    id            INT AUTO_INCREMENT PRIMARY KEY,
    mese          CHAR(7)       NOT NULL,
    categoria_id  INT           NOT NULL,
    importo       DECIMAL(10,2) NOT NULL,
    CHECK (importo > 0),
    UNIQUE (mese, categoria_id),
    FOREIGN KEY (categoria_id) REFERENCES categorie(id)
) ENGINE = InnoDB;

-- ---------------------------------------------------------
-- b) DATI DI ESEMPIO
-- ---------------------------------------------------------

INSERT INTO categorie (nome) VALUES ('Alimentari');
INSERT INTO categorie (nome) VALUES ('Trasporti');
INSERT INTO categorie (nome) VALUES ('Svago');

INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-01-05', 120.00, 1, 'Spesa supermercato');
INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-01-15',  25.00, 1, 'Pranzo');
INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-01-20', 175.50, 1, 'Spesa mensile');
INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-01-10',  60.00, 2, 'Abbonamento bus');
INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-01-22',  60.00, 2, 'Benzina');
INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ('2026-02-03',  30.00, 3, 'Cinema');

INSERT INTO budget (mese, categoria_id, importo) VALUES ('2026-01', 1, 300.00);
INSERT INTO budget (mese, categoria_id, importo) VALUES ('2026-01', 2, 150.00);
INSERT INTO budget (mese, categoria_id, importo) VALUES ('2026-02', 3,  50.00);

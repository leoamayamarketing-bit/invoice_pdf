-- ============================================================
-- Sistema de Facturación / Presupuestos Web
-- SQL Schema para MySQL (XAMPP)
-- ============================================================

CREATE DATABASE IF NOT EXISTS facturacion
  CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

USE facturacion;

-- ============================================================
-- EMPRESA (datos del emisor)
-- ============================================================
CREATE TABLE IF NOT EXISTS empresas (
    id            INT AUTO_INCREMENT PRIMARY KEY,
    nombre        VARCHAR(255) NOT NULL,
    cuit          VARCHAR(20)  NOT NULL,
    condicion_iva VARCHAR(100) NOT NULL DEFAULT 'Responsable Inscripto',
    direccion     VARCHAR(255),
    ciudad        VARCHAR(100),
    provincia     VARCHAR(100),
    codigo_postal VARCHAR(20),
    telefono      VARCHAR(50),
    email         VARCHAR(255),
    website       VARCHAR(255),
    logo          VARCHAR(255) DEFAULT 'assets/img/logo.png',
    created_at    TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

-- ============================================================
-- CLIENTES
-- ============================================================
CREATE TABLE IF NOT EXISTS clientes (
    id            INT AUTO_INCREMENT PRIMARY KEY,
    nombre        VARCHAR(255) NOT NULL,
    cuit          VARCHAR(20),
    condicion_iva VARCHAR(100) DEFAULT 'Consumidor Final',
    direccion     VARCHAR(255),
    ciudad        VARCHAR(100),
    provincia     VARCHAR(100),
    codigo_postal VARCHAR(20),
    telefono      VARCHAR(50),
    email         VARCHAR(255),
    created_at    TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

-- ============================================================
-- PRESUPUESTOS / COTIZACIONES
-- ============================================================
CREATE TABLE IF NOT EXISTS presupuestos (
    id              INT AUTO_INCREMENT PRIMARY KEY,
    empresa_id      INT NOT NULL,
    cliente_id      INT NOT NULL,
    titulo          VARCHAR(100) DEFAULT 'PRESUPUESTO',
    numero          VARCHAR(50) NOT NULL UNIQUE,
    fecha_emision   DATE NOT NULL,
    fecha_validez   DATE,
    forma_pago      TEXT,
    plazo_entrega   VARCHAR(255),
    observaciones   TEXT,
    subtotal        DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    iva_total       DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    total           DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    estado          ENUM('pendiente','aprobado','rechazado','vencido') DEFAULT 'pendiente',
    created_at      TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (empresa_id) REFERENCES empresas(id),
    FOREIGN KEY (cliente_id) REFERENCES clientes(id)
) ENGINE=InnoDB;

-- ============================================================
-- ITEMS DEL PRESUPUESTO
-- ============================================================
CREATE TABLE IF NOT EXISTS presupuesto_items (
    id              INT AUTO_INCREMENT PRIMARY KEY,
    presupuesto_id  INT NOT NULL,
    descripcion     VARCHAR(255) NOT NULL,
    cantidad        INT NOT NULL DEFAULT 1,
    precio_unitario DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    iva_porcentaje  DECIMAL(5,2) NOT NULL DEFAULT 21.00,
    subtotal        DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    FOREIGN KEY (presupuesto_id) REFERENCES presupuestos(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- ============================================================
-- FACTURAS (a futuro)
-- ============================================================
CREATE TABLE IF NOT EXISTS facturas (
    id              INT AUTO_INCREMENT PRIMARY KEY,
    empresa_id      INT NOT NULL,
    cliente_id      INT NOT NULL,
    tipo            ENUM('A','B','C','E') NOT NULL DEFAULT 'B',
    punto_venta     VARCHAR(4) NOT NULL DEFAULT '0001',
    numero          VARCHAR(50) NOT NULL UNIQUE,
    cae             VARCHAR(20),
    cae_vencimiento DATE,
    fecha_emision   DATE NOT NULL,
    fecha_vencimiento DATE,
    subtotal        DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    iva_21          DECIMAL(14,2) DEFAULT 0.00,
    iva_105         DECIMAL(14,2) DEFAULT 0.00,
    iva_27          DECIMAL(14,2) DEFAULT 0.00,
    total_iva       DECIMAL(14,2) DEFAULT 0.00,
    percepcion_iibb DECIMAL(14,2) DEFAULT 0.00,
    otros_tributos  DECIMAL(14,2) DEFAULT 0.00,
    total           DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    observaciones   TEXT,
    created_at      TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (empresa_id) REFERENCES empresas(id),
    FOREIGN KEY (cliente_id) REFERENCES clientes(id)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS factura_items (
    id              INT AUTO_INCREMENT PRIMARY KEY,
    factura_id      INT NOT NULL,
    descripcion     VARCHAR(255) NOT NULL,
    cantidad        INT NOT NULL DEFAULT 1,
    precio_unitario DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    iva_porcentaje  DECIMAL(5,2) NOT NULL DEFAULT 21.00,
    subtotal        DECIMAL(14,2) NOT NULL DEFAULT 0.00,
    FOREIGN KEY (factura_id) REFERENCES facturas(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- ============================================================
-- DATOS INICIALES
-- ============================================================
INSERT INTO empresas (nombre, cuit, condicion_iva, direccion, ciudad, provincia, telefono, email, website)
VALUES ('Mi Empresa S.R.L.', '30-12345678-9', 'Responsable Inscripto',
        'Av. Corrientes 1234', 'CABA', 'Buenos Aires',
        '+54 11 1234-5678', 'contacto@miempresa.com', 'www.miempresa.com');

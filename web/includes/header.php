<?php
/**
 * Header HTML común
 */
?>
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title><?= h($pageTitle ?? 'Sistema de Facturacion') ?></title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.3/dist/css/bootstrap.min.css" rel="stylesheet">
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap-icons@1.11.3/font/bootstrap-icons.min.css">
    <link rel="stylesheet" href="assets/css/style.css">
</head>
<body>

<nav class="navbar navbar-expand-lg navbar-dark bg-dark mb-4">
    <div class="container">
        <a class="navbar-brand" href="index.php">
            <i class="bi bi-receipt"></i> Facturacion
        </a>
        <button class="navbar-toggler" type="button" data-bs-toggle="collapse" data-bs-target="#navbarNav">
            <span class="navbar-toggler-icon"></span>
        </button>
        <div class="collapse navbar-collapse" id="navbarNav">
            <ul class="navbar-nav">
                <li class="nav-item dropdown">
                    <a class="nav-link dropdown-toggle" href="#" role="button" data-bs-toggle="dropdown">
                        <i class="bi bi-file-earmark-text"></i> Presupuestos
                    </a>
                    <ul class="dropdown-menu">
                        <li><a class="dropdown-item" href="modules/quote/create.php">Nuevo Presupuesto</a></li>
                        <li><a class="dropdown-item" href="modules/quote/list.php">Listar Presupuestos</a></li>
                    </ul>
                </li>
                <li class="nav-item dropdown">
                    <a class="nav-link dropdown-toggle" href="#" role="button" data-bs-toggle="dropdown">
                        <i class="bi bi-file-earmark-pdf"></i> Facturas
                    </a>
                    <ul class="dropdown-menu">
                        <li><a class="dropdown-item" href="modules/invoice/create.php">Nueva Factura</a></li>
                        <li><a class="dropdown-item" href="modules/invoice/list.php">Listar Facturas</a></li>
                    </ul>
                </li>
                <li class="nav-item">
                    <a class="nav-link" href="modules/clientes.php">
                        <i class="bi bi-people"></i> Clientes
                    </a>
                </li>
                <li class="nav-item">
                    <a class="nav-link" href="modules/empresa.php">
                        <i class="bi bi-building"></i> Mi Empresa
                    </a>
                </li>
            </ul>
        </div>
    </div>
</nav>

<main class="container">

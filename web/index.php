<?php
/**
 * Index / Dashboard
 */

$pageTitle = 'Inicio';
require_once __DIR__ . '/includes/header.php';
require_once __DIR__ . '/config/database.php';
require_once __DIR__ . '/includes/functions.php';

$pdo = getDB();

// Estadísticas
$totalPresupuestos = $pdo->query("SELECT COUNT(*) FROM presupuestos")->fetchColumn();
$totalFacturas     = $pdo->query("SELECT COUNT(*) FROM facturas")->fetchColumn();
$totalClientes     = $pdo->query("SELECT COUNT(*) FROM clientes")->fetchColumn();
$totalPendientes   = $pdo->query("SELECT COUNT(*) FROM presupuestos WHERE estado='pendiente'")->fetchColumn();
?>

<div class="row mb-4">
    <div class="col">
        <h1><i class="bi bi-receipt"></i> Panel de Control</h1>
        <p class="text-muted">Sistema de facturación y presupuestos</p>
    </div>
</div>

<div class="row g-4">
    <div class="col-md-3">
        <div class="card text-bg-primary">
            <div class="card-body text-center">
                <h5 class="card-title"><i class="bi bi-file-earmark-text"></i> Presupuestos</h5>
                <p class="display-6"><?= $totalPresupuestos ?></p>
                <a href="modules/quote/list.php" class="btn btn-outline-light btn-sm">Ver todos</a>
            </div>
        </div>
    </div>
    <div class="col-md-3">
        <div class="card text-bg-success">
            <div class="card-body text-center">
                <h5 class="card-title"><i class="bi bi-file-earmark-pdf"></i> Facturas</h5>
                <p class="display-6"><?= $totalFacturas ?></p>
                <a href="modules/invoice/list.php" class="btn btn-outline-light btn-sm">Ver todos</a>
            </div>
        </div>
    </div>
    <div class="col-md-3">
        <div class="card text-bg-warning">
            <div class="card-body text-center">
                <h5 class="card-title"><i class="bi bi-clock"></i> Pendientes</h5>
                <p class="display-6"><?= $totalPendientes ?></p>
                <a href="modules/quote/list.php?estado=pendiente" class="btn btn-outline-light btn-sm">Ver</a>
            </div>
        </div>
    </div>
    <div class="col-md-3">
        <div class="card text-bg-info">
            <div class="card-body text-center">
                <h5 class="card-title"><i class="bi bi-people"></i> Clientes</h5>
                <p class="display-6"><?= $totalClientes ?></p>
                <a href="modules/clientes.php" class="btn btn-outline-dark btn-sm">Ver todos</a>
            </div>
        </div>
    </div>
</div>

<div class="row mt-4">
    <div class="col-md-6">
        <div class="card">
            <div class="card-header">
                <i class="bi bi-lightning"></i> Acciones rápidas
            </div>
            <div class="card-body">
                <div class="d-grid gap-2">
                    <a href="modules/quote/create.php" class="btn btn-primary">
                        <i class="bi bi-plus-circle"></i> Nuevo Presupuesto
                    </a>
                    <a href="modules/invoice/create.php" class="btn btn-success">
                        <i class="bi bi-plus-circle"></i> Nueva Factura
                    </a>
                    <a href="modules/clientes.php?accion=crear" class="btn btn-outline-secondary">
                        <i class="bi bi-person-plus"></i> Nuevo Cliente
                    </a>
                </div>
            </div>
        </div>
    </div>
</div>

<?php require_once __DIR__ . '/includes/footer.php'; ?>

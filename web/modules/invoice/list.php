<?php
/**
 * Listado de facturas
 */

$pageTitle = 'Facturas';
require_once __DIR__ . '/../../includes/header.php';
require_once __DIR__ . '/../../config/database.php';
require_once __DIR__ . '/../../includes/functions.php';

$pdo = getDB();

$facturas = $pdo->query("
    SELECT f.*, c.nombre AS cliente
    FROM facturas f
    JOIN clientes c ON c.id = f.cliente_id
    ORDER BY f.created_at DESC
")->fetchAll();
?>

<div class="d-flex justify-content-between align-items-center mb-3">
    <h1><i class="bi bi-file-earmark-pdf"></i> Facturas</h1>
    <a href="create.php" class="btn btn-success"><i class="bi bi-plus"></i> Nueva Factura</a>
</div>

<table class="table table-hover">
    <thead class="table-dark">
        <tr>
            <th>Número</th>
            <th>Tipo</th>
            <th>Cliente</th>
            <th>Fecha</th>
            <th class="text-end">Total</th>
            <th>CAE</th>
            <th>Acciones</th>
        </tr>
    </thead>
    <tbody>
    <?php if (empty($facturas)): ?>
        <tr><td colspan="7" class="text-center text-muted">Sin facturas</td></tr>
    <?php else: foreach ($facturas as $f): ?>
        <tr>
            <td><?= h($f['numero']) ?></td>
            <td><?= h($f['tipo']) ?></td>
            <td><?= h($f['cliente']) ?></td>
            <td><?= dateES($f['fecha_emision']) ?></td>
            <td class="text-end"><?= currency($f['total']) ?></td>
            <td><small class="text-muted"><?= h($f['cae'] ?: '-') ?></small></td>
            <td>
                <a href="view.php?id=<?= $f['id'] ?>" class="btn btn-sm btn-outline-primary" title="Ver PDF">
                    <i class="bi bi-eye"></i>
                </a>
            </td>
        </tr>
    <?php endforeach; endif; ?>
    </tbody>
</table>

<?php require_once __DIR__ . '/../../includes/footer.php'; ?>

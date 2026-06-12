<?php
/**
 * Listado de presupuestos
 */

$pageTitle = 'Presupuestos';
require_once __DIR__ . '/../../includes/header.php';
require_once __DIR__ . '/../../config/database.php';
require_once __DIR__ . '/../../includes/functions.php';

$pdo = getDB();

$estado = $_GET['estado'] ?? '';
$where  = $estado ? "WHERE p.estado = :estado" : "";
$sql    = "SELECT p.*, c.nombre AS cliente
           FROM presupuestos p
           JOIN clientes c ON c.id = p.cliente_id
           {$where}
           ORDER BY p.created_at DESC";
$stmt   = $pdo->prepare($sql);
if ($estado) $stmt->execute(['estado' => $estado]);
else $stmt->execute();
$presupuestos = $stmt->fetchAll();
?>

<div class="d-flex justify-content-between align-items-center mb-3">
    <h1><i class="bi bi-file-earmark-text"></i> Presupuestos</h1>
    <a href="create.php" class="btn btn-primary"><i class="bi bi-plus"></i> Nuevo</a>
</div>

<table class="table table-hover">
    <thead class="table-dark">
        <tr>
            <th>Número</th>
            <th>Cliente</th>
            <th>Fecha</th>
            <th>Válido hasta</th>
            <th class="text-end">Total</th>
            <th>Estado</th>
            <th>Acciones</th>
        </tr>
    </thead>
    <tbody>
    <?php if (empty($presupuestos)): ?>
        <tr><td colspan="7" class="text-center text-muted">Sin presupuestos</td></tr>
    <?php else: foreach ($presupuestos as $p): ?>
        <tr>
            <td><?= h($p['numero']) ?></td>
            <td><?= h($p['cliente']) ?></td>
            <td><?= dateES($p['fecha_emision']) ?></td>
            <td><?= dateES($p['fecha_validez']) ?></td>
            <td class="text-end"><?= currency($p['total']) ?></td>
            <td><?= estadoBadge($p['estado']) ?></td>
            <td>
                <a href="view.php?id=<?= $p['id'] ?>" class="btn btn-sm btn-outline-primary" title="Ver PDF">
                    <i class="bi bi-eye"></i>
                </a>
                <a href="edit.php?id=<?= $p['id'] ?>" class="btn btn-sm btn-outline-secondary" title="Editar">
                    <i class="bi bi-pencil"></i>
                </a>
            </td>
        </tr>
    <?php endforeach; endif; ?>
    </tbody>
</table>

<?php require_once __DIR__ . '/../../includes/footer.php'; ?>

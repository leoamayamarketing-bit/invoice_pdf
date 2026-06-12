<?php
/**
 * CRUD de Clientes
 */

$pageTitle = 'Clientes';
require_once __DIR__ . '/../includes/header.php';
require_once __DIR__ . '/../config/database.php';
require_once __DIR__ . '/../includes/functions.php';

$pdo  = getDB();
$accion = $_GET['accion'] ?? 'listar';
$id     = (int)($_GET['id'] ?? 0);

// ── Guardar ──
if ($_SERVER['REQUEST_METHOD'] === 'POST' && $accion === 'crear') {
    $stmt = $pdo->prepare("INSERT INTO clientes (nombre, cuit, condicion_iva, direccion, ciudad, provincia, telefono, email) VALUES (?,?,?,?,?,?,?,?)");
    $stmt->execute([
        $_POST['nombre'], $_POST['cuit'], $_POST['condicion_iva'],
        $_POST['direccion'], $_POST['ciudad'], $_POST['provincia'],
        $_POST['telefono'], $_POST['email']
    ]);
    redirect('clientes.php');
}

if ($_SERVER['REQUEST_METHOD'] === 'POST' && $accion === 'editar' && $id) {
    $stmt = $pdo->prepare("UPDATE clientes SET nombre=?, cuit=?, condicion_iva=?, direccion=?, ciudad=?, provincia=?, telefono=?, email=? WHERE id=?");
    $stmt->execute([
        $_POST['nombre'], $_POST['cuit'], $_POST['condicion_iva'],
        $_POST['direccion'], $_POST['ciudad'], $_POST['provincia'],
        $_POST['telefono'], $_POST['email'], $id
    ]);
    redirect('clientes.php');
}

if ($accion === 'eliminar' && $id) {
    $pdo->prepare("DELETE FROM clientes WHERE id=?")->execute([$id]);
    redirect('clientes.php');
}

// ── Formulario ──
if (($accion === 'crear' || $accion === 'editar')) {
    $cliente = [];
    if ($accion === 'editar' && $id) {
        $stmt = $pdo->prepare("SELECT * FROM clientes WHERE id=?");
        $stmt->execute([$id]);
        $cliente = $stmt->fetch();
        if (!$cliente) { echo "<div class='alert alert-danger'>Cliente no encontrado</div>"; require __DIR__ . '/../includes/footer.php'; exit; }
    }
    ?>
    <h1><?= $accion === 'crear' ? 'Nuevo Cliente' : 'Editar Cliente' ?></h1>
    <form method="POST" class="row g-3">
        <div class="col-md-6">
            <label class="form-label">Nombre / Razón Social</label>
            <input type="text" name="nombre" class="form-control" value="<?= h($cliente['nombre'] ?? '') ?>" required>
        </div>
        <div class="col-md-3">
            <label class="form-label">CUIT / DNI</label>
            <input type="text" name="cuit" class="form-control" value="<?= h($cliente['cuit'] ?? '') ?>">
        </div>
        <div class="col-md-3">
            <label class="form-label">Condición IVA</label>
            <select name="condicion_iva" class="form-select">
                <option value="">Seleccione...</option>
                <option value="IVA Responsable Inscripto" <?= isset($cliente['condicion_iva']) && $cliente['condicion_iva'] === 'IVA Responsable Inscripto' ? 'selected' : '' ?>>IVA Responsable Inscripto</option>
                <option value="IVA Sujeto Exento" <?= isset($cliente['condicion_iva']) && $cliente['condicion_iva'] === 'IVA Sujeto Exento' ? 'selected' : '' ?>>IVA Sujeto Exento</option>
                <option value="Consumidor Final" <?= isset($cliente['condicion_iva']) && $cliente['condicion_iva'] === 'Consumidor Final' ? 'selected' : '' ?>>Consumidor Final</option>
                <option value="Monotributista" <?= isset($cliente['condicion_iva']) && $cliente['condicion_iva'] === 'Monotributista' ? 'selected' : '' ?>>Monotributista</option>
            </select>
        </div>
        <div class="col-md-6">
            <label class="form-label">Dirección</label>
            <input type="text" name="direccion" class="form-control" value="<?= h($cliente['direccion'] ?? '') ?>">
        </div>
        <div class="col-md-3">
            <label class="form-label">Ciudad</label>
            <input type="text" name="ciudad" class="form-control" value="<?= h($cliente['ciudad'] ?? '') ?>">
        </div>
        <div class="col-md-3">
            <label class="form-label">Provincia</label>
            <input type="text" name="provincia" class="form-control" value="<?= h($cliente['provincia'] ?? '') ?>">
        </div>
        <div class="col-md-3">
            <label class="form-label">Teléfono</label>
            <input type="text" name="telefono" class="form-control" value="<?= h($cliente['telefono'] ?? '') ?>">
        </div>
        <div class="col-md-3">
            <label class="form-label">Email</label>
            <input type="email" name="email" class="form-control" value="<?= h($cliente['email'] ?? '') ?>">
        </div>
        <div class="col-12">
            <button type="submit" class="btn btn-primary"><i class="bi bi-save"></i> Guardar</button>
            <a href="clientes.php" class="btn btn-outline-secondary">Cancelar</a>
        </div>
    </form>
    <?php
    require __DIR__ . '/../includes/footer.php';
    exit;
}

// ── Listado ──
$stmt = $pdo->query("SELECT * FROM clientes ORDER BY nombre");
$clientes = $stmt->fetchAll();
?>

<div class="d-flex justify-content-between align-items-center mb-3">
    <h1><i class="bi bi-people"></i> Clientes</h1>
    <a href="clientes.php?accion=crear" class="btn btn-primary"><i class="bi bi-plus"></i> Nuevo Cliente</a>
</div>

<table class="table table-hover">
    <thead class="table-dark">
        <tr>
            <th>Nombre</th>
            <th>CUIT</th>
            <th>Teléfono</th>
            <th>Email</th>
            <th>Acciones</th>
        </tr>
    </thead>
    <tbody>
    <?php if (empty($clientes)): ?>
        <tr><td colspan="5" class="text-center text-muted">Sin clientes</td></tr>
    <?php else: foreach ($clientes as $c): ?>
        <tr>
            <td><?= h($c['nombre']) ?></td>
            <td><?= h($c['cuit'] ?: '-') ?></td>
            <td><?= h($c['telefono'] ?: '-') ?></td>
            <td><?= h($c['email'] ?: '-') ?></td>
            <td>
                <a href="clientes.php?accion=editar&id=<?= $c['id'] ?>" class="btn btn-sm btn-outline-secondary"><i class="bi bi-pencil"></i></a>
                <a href="clientes.php?accion=eliminar&id=<?= $c['id'] ?>" class="btn btn-sm btn-outline-danger" onclick="return confirm('¿Eliminar?')"><i class="bi bi-trash"></i></a>
            </td>
        </tr>
    <?php endforeach; endif; ?>
    </tbody>
</table>

<?php require_once __DIR__ . '/../includes/footer.php'; ?>

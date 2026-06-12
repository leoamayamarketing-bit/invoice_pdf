<?php
/**
 * Nuevo Presupuesto — Formulario + guardado
 */

$pageTitle = 'Nuevo Presupuesto';
require_once __DIR__ . '/../../includes/header.php';
require_once __DIR__ . '/../../config/database.php';
require_once __DIR__ . '/../../includes/functions.php';

$pdo = getDB();

// Obtener empresa y clientes
$empresa  = $pdo->query("SELECT * FROM empresas LIMIT 1")->fetch();
$clientes = $pdo->query("SELECT * FROM clientes ORDER BY nombre")->fetchAll();

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $empresa_id    = (int)$_POST['empresa_id'];
    $cliente_id    = (int)$_POST['cliente_id'];
    $titulo        = $_POST['titulo'] ?: 'PRESUPUESTO';
    $numero        = $_POST['numero'] ?: 'P-' . date('Ymd') . '-' . rand(100, 999);
    $fecha_emision = $_POST['fecha_emision'] ?: date('Y-m-d');
    $fecha_validez = $_POST['fecha_validez'] ?: date('Y-m-d', strtotime('+30 days'));
    $forma_pago    = $_POST['forma_pago'] ?? '';
    $plazo_entrega = $_POST['plazo_entrega'] ?? '';
    $observaciones = $_POST['observaciones'] ?? '';
    $estado        = 'pendiente';

    $items = [];
    $subtotal = 0;
    $iva_total = 0;

    if (!empty($_POST['descripcion'])) {
        foreach ($_POST['descripcion'] as $i => $desc) {
            $desc = trim($desc);
            if ($desc === '') continue;
            $cant = max(1, (int)($_POST['cantidad'][$i] ?? 1));
            $precio = (float)($_POST['precio_unitario'][$i] ?? 0);
            $iva_pct = (float)($_POST['iva_porcentaje'][$i] ?? 21);
            $sub = $cant * $precio;
            $iva = $sub * ($iva_pct / 100);
            $subtotal += $sub;
            $iva_total += $iva;
            $items[] = [
                'descripcion'     => $desc,
                'cantidad'        => $cant,
                'precio_unitario' => $precio,
                'iva_porcentaje'  => $iva_pct,
                'subtotal'        => $sub,
            ];
        }
    }

    $total = $subtotal + $iva_total;

    $pdo->beginTransaction();
    try {
        $stmt = $pdo->prepare("INSERT INTO presupuestos
            (empresa_id, cliente_id, titulo, numero, fecha_emision, fecha_validez,
             forma_pago, plazo_entrega, observaciones, subtotal, iva_total, total, estado)
            VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)");
        $stmt->execute([
            $empresa_id, $cliente_id, $titulo, $numero, $fecha_emision, $fecha_validez,
            $forma_pago, $plazo_entrega, $observaciones, $subtotal, $iva_total, $total, $estado
        ]);
        $presupuesto_id = $pdo->lastInsertId();

        $stmtItem = $pdo->prepare("INSERT INTO presupuesto_items
            (presupuesto_id, descripcion, cantidad, precio_unitario, iva_porcentaje, subtotal)
            VALUES (?,?,?,?,?,?)");
        foreach ($items as $it) {
            $stmtItem->execute([
                $presupuesto_id, $it['descripcion'], $it['cantidad'],
                $it['precio_unitario'], $it['iva_porcentaje'], $it['subtotal']
            ]);
        }

        $pdo->commit();
        redirect("view.php?id={$presupuesto_id}");
    } catch (Exception $e) {
        $pdo->rollBack();
        $error = $e->getMessage();
    }
}
?>

<h1><i class="bi bi-plus-circle"></i> Nuevo Presupuesto</h1>
<hr>

<?php if (!empty($error)): ?>
    <div class="alert alert-danger"><?= h($error) ?></div>
<?php endif; ?>

<form method="POST" id="formPresupuesto">
    <div class="row">
        <div class="col-md-6 mb-3">
            <label class="form-label">Empresa</label>
            <select name="empresa_id" class="form-select" required>
                <?php if ($empresa): ?>
                    <option value="<?= $empresa['id'] ?>"><?= h($empresa['nombre']) ?> (<?= h($empresa['cuit']) ?>)</option>
                <?php else: ?>
                    <option value="">— Sin empresas —</option>
                <?php endif; ?>
            </select>
        </div>
        <div class="col-md-6 mb-3">
            <label class="form-label">Cliente</label>
            <select name="cliente_id" class="form-select" required>
                <option value="">Seleccione...</option>
                <?php foreach ($clientes as $c): ?>
                    <option value="<?= $c['id'] ?>"><?= h($c['nombre']) ?> (<?= h($c['cuit'] ?: '-') ?>)</option>
                <?php endforeach; ?>
            </select>
        </div>
    </div>

    <div class="row">
        <div class="col-md-3 mb-3">
            <label class="form-label">Título</label>
            <input type="text" name="titulo" class="form-control" value="PRESUPUESTO">
        </div>
        <div class="col-md-3 mb-3">
            <label class="form-label">Número</label>
            <input type="text" name="numero" class="form-control" value="P-<?= date('Ymd') ?>-<?= rand(100,999) ?>">
        </div>
        <div class="col-md-3 mb-3">
            <label class="form-label">Fecha Emisión</label>
            <input type="date" name="fecha_emision" class="form-control" value="<?= date('Y-m-d') ?>">
        </div>
        <div class="col-md-3 mb-3">
            <label class="form-label">Válido hasta</label>
            <input type="date" name="fecha_validez" class="form-control" value="<?= date('Y-m-d', strtotime('+30 days')) ?>">
        </div>
    </div>

    <h5 class="mt-3">Items</h5>
    <hr>
    <div id="itemsContainer">
        <div class="row item-row mb-2">
            <div class="col-md-5">
                <input type="text" name="descripcion[]" class="form-control" placeholder="Descripción" required>
            </div>
            <div class="col-md-1">
                <input type="number" name="cantidad[]" class="form-control" value="1" min="1">
            </div>
            <div class="col-md-2">
                <input type="number" name="precio_unitario[]" class="form-control precio" step="0.01" value="0" required>
            </div>
            <div class="col-md-2">
                <select name="iva_porcentaje[]" class="form-select iva">
                    <option value="21">21%</option>
                    <option value="10.5">10.5%</option>
                    <option value="27">27%</option>
                    <option value="0">0%</option>
                </select>
            </div>
            <div class="col-md-2 d-flex">
                <span class="form-control-plaintext subtotal-text">$ 0.00</span>
                <button type="button" class="btn btn-outline-danger btn-sm ms-1" onclick="this.closest('.item-row').remove()">
                    <i class="bi bi-trash"></i>
                </button>
            </div>
        </div>
    </div>

    <button type="button" class="btn btn-outline-secondary btn-sm mb-3" onclick="addItem()">
        <i class="bi bi-plus"></i> Agregar item
    </button>

    <div class="row">
        <div class="col-md-4 mb-3">
            <label class="form-label">Forma de pago</label>
            <input type="text" name="forma_pago" class="form-control" placeholder="Ej: Transferencia bancaria">
        </div>
        <div class="col-md-4 mb-3">
            <label class="form-label">Plazo de entrega</label>
            <input type="text" name="plazo_entrega" class="form-control" placeholder="Ej: 15 días hábiles">
        </div>
        <div class="col-md-4 mb-3">
            <label class="form-label">Estado</label>
            <input type="text" class="form-control" value="Pendiente" disabled>
        </div>
    </div>

    <div class="mb-3">
        <label class="form-label">Observaciones</label>
        <textarea name="observaciones" class="form-control" rows="3" placeholder="Términos y condiciones..."></textarea>
    </div>

    <button type="submit" class="btn btn-primary btn-lg">
        <i class="bi bi-save"></i> Generar Presupuesto
    </button>
    <a href="list.php" class="btn btn-outline-secondary btn-lg">Cancelar</a>
</form>

<script>
function addItem() {
    const container = document.getElementById('itemsContainer');
    const row = document.createElement('div');
    row.className = 'row item-row mb-2';
    row.innerHTML = `
        <div class="col-md-5">
            <input type="text" name="descripcion[]" class="form-control" placeholder="Descripción" required>
        </div>
        <div class="col-md-1">
            <input type="number" name="cantidad[]" class="form-control" value="1" min="1">
        </div>
        <div class="col-md-2">
            <input type="number" name="precio_unitario[]" class="form-control precio" step="0.01" value="0" required>
        </div>
        <div class="col-md-2">
            <select name="iva_porcentaje[]" class="form-select iva">
                <option value="21">21%</option>
                <option value="10.5">10.5%</option>
                <option value="27">27%</option>
                <option value="0">0%</option>
            </select>
        </div>
        <div class="col-md-2 d-flex">
            <span class="form-control-plaintext subtotal-text">$ 0.00</span>
            <button type="button" class="btn btn-outline-danger btn-sm ms-1" onclick="this.closest('.item-row').remove()">
                <i class="bi bi-trash"></i>
            </button>
        </div>
    `;
    container.appendChild(row);
}
</script>

<?php require_once __DIR__ . '/../../includes/footer.php'; ?>

<?php
/**
 * Template HTML unificado para visualización de facturas y presupuestos
 * Variables disponibles:
 *   $doc   → datos del documento (join empresa + cliente)
 *   $items → array de items
 *   $type  → 'quote' | 'invoice'
 */
if (!isset($doc) || !isset($items)) return;
$isInvoice = ($type === 'invoice');
$isQuote   = !$isInvoice;
$tipoDoc   = $isInvoice ? 'Factura' : 'Presupuesto';
?>
<div class="row mb-4">
    <div class="col-6">
        <?php $logoPath = __DIR__ . '/../../' . ($doc['logo'] ?? ''); ?>
        <?php if (!empty($doc['logo']) && file_exists($logoPath)): ?>
            <img src="<?= h($doc['logo']) ?>" alt="Logo" style="max-height:60px;" class="mb-2">
        <?php endif; ?>
        <h4><?= h($doc['empresa_nombre'] ?? '') ?></h4>
        <p class="small mb-1">CUIT: <?= h($doc['empresa_cuit'] ?? '') ?></p>
        <p class="small mb-1"><?= h($doc['empresa_direccion'] ?? '') ?></p>
        <p class="small mb-1"><?= h(($doc['empresa_ciudad'] ?? '') . ', ' . ($doc['empresa_provincia'] ?? '')) ?></p>
        <p class="small">Tel: <?= h($doc['empresa_telefono'] ?? '') ?> | Email: <?= h($doc['empresa_email'] ?? '') ?></p>
    </div>
    <div class="col-6 text-end">
        <h2><?= h($isInvoice ? ($doc['tipo'] ?? 'FACTURA') : ($doc['titulo'] ?? 'PRESUPUESTO')) ?></h2>
        <?php if ($isInvoice): ?>
            <p class="fs-5">Pto. Venta: <strong><?= h($doc['punto_venta'] ?? '') ?></strong> | Nro: <strong><?= h($doc['numero'] ?? '') ?></strong></p>
        <?php else: ?>
            <p class="fs-5">Nro: <strong><?= h($doc['numero'] ?? '') ?></strong></p>
        <?php endif; ?>
        <p class="small">Emisión: <?= dateES($doc['fecha_emision'] ?? '') ?></p>
        <?php if ($isQuote): ?>
            <p class="small">Válido hasta: <?= dateES($doc['fecha_validez'] ?? '') ?></p>
        <?php endif; ?>
    </div>
</div>
<hr>

<div class="row mb-4">
    <div class="col-6">
        <h6>CLIENTE</h6>
        <p class="mb-1"><strong><?= h($doc['cliente_nombre'] ?? '') ?></strong></p>
        <p class="small mb-1">CUIT/DNI: <?= h($doc['cliente_cuit'] ?: '-') ?></p>
        <?php if (!empty($doc['cliente_direccion'])): ?>
        <p class="small mb-1"><?= h($doc['cliente_direccion']) ?></p>
        <p class="small"><?= h(($doc['cliente_ciudad'] ?? '') . ', ' . ($doc['cliente_provincia'] ?? '')) ?></p>
        <?php endif; ?>
    </div>
    <?php if ($isQuote): ?>
    <div class="col-6 text-end">
        <span class="badge bg-<?= ($doc['estado'] ?? 'pendiente') === 'pendiente' ? 'warning' : (($doc['estado'] ?? '') === 'aprobado' ? 'success' : 'secondary') ?> fs-6">
            <?= ucfirst($doc['estado'] ?? 'pendiente') ?>
        </span>
    </div>
    <?php endif; ?>
</div>

<table class="table table-bordered">
    <thead class="table-dark">
        <tr>
            <th>Descripción</th>
            <th class="text-center">Cant.</th>
            <th class="text-end">P. Unit.</th>
            <th class="text-center">IVA</th>
            <th class="text-end">Subtotal</th>
        </tr>
    </thead>
    <tbody>
        <?php foreach ($items as $it): ?>
        <tr>
            <td><?= h($it['descripcion']) ?></td>
            <td class="text-center"><?= (int)$it['cantidad'] ?></td>
            <td class="text-end"><?= currency($it['precio_unitario']) ?></td>
            <td class="text-center"><?= (float)$it['iva_porcentaje'] ?>%</td>
            <td class="text-end"><?= currency($it['subtotal']) ?></td>
        </tr>
        <?php endforeach; ?>
    </tbody>
    <tfoot>
        <tr><td colspan="4" class="text-end"><strong>Subtotal</strong></td>
            <td class="text-end"><?= currency($doc['subtotal'] ?? 0) ?></td></tr>
        <?php if ((float)($doc['iva_total'] ?? 0) > 0.01): ?>
        <tr><td colspan="4" class="text-end">IVA</td>
            <td class="text-end"><?= currency($doc['iva_total']) ?></td></tr>
        <?php endif; ?>
        <tr class="fw-bold"><td colspan="4" class="text-end">TOTAL</td>
            <td class="text-end fs-5"><?= currency($doc['total'] ?? 0) ?></td></tr>
    </tfoot>
</table>

<?php if ($isQuote && (!empty($doc['forma_pago']) || !empty($doc['plazo_entrega']) || !empty($doc['observaciones']))): ?>
<div class="row mt-3">
    <div class="col-12">
        <h6>Términos y Condiciones</h6>
        <?php if (!empty($doc['forma_pago'])): ?>
            <p class="small mb-1">Forma de pago: <?= h($doc['forma_pago']) ?></p>
        <?php endif; ?>
        <?php if (!empty($doc['plazo_entrega'])): ?>
            <p class="small mb-1">Plazo de entrega: <?= h($doc['plazo_entrega']) ?></p>
        <?php endif; ?>
        <?php if (!empty($doc['observaciones'])): ?>
            <p class="small"><?= nl2br(h($doc['observaciones'])) ?></p>
        <?php endif; ?>
    </div>
</div>
<?php endif; ?>

<?php if ($isInvoice && !empty($doc['cae'])): ?>
<div class="row mt-3">
    <div class="col-12 text-center">
        <p class="small">CAE: <?= h($doc['cae']) ?> | Vto: <?= dateES($doc['cae_vencimiento'] ?? '') ?></p>
    </div>
</div>
<?php endif; ?>

<?php
/**
 * Vista / docx + PDF de factura
 */

require_once __DIR__ . '/../../config/database.php';
require_once __DIR__ . '/../../includes/functions.php';
require_once __DIR__ . '/../../includes/DocxGenerator.php';

$pdo = getDB();
$id  = (int)($_GET['id'] ?? 0);

$stmt = $pdo->prepare("SELECT f.*,
    e.nombre AS empresa_nombre, e.cuit AS empresa_cuit, e.condicion_iva,
    e.direccion AS empresa_direccion, e.ciudad AS empresa_ciudad,
    e.provincia AS empresa_provincia, e.telefono AS empresa_telefono,
    e.email AS empresa_email, e.website AS empresa_website, e.logo,
    c.nombre AS cliente_nombre, c.cuit AS cliente_cuit
    FROM facturas f
    JOIN empresas e ON e.id = f.empresa_id
    JOIN clientes c ON c.id = f.cliente_id
    WHERE f.id = ?");
$stmt->execute([$id]);
$f = $stmt->fetch();

if (!$f) {
    die("Factura no encontrada");
}

$stmtItems = $pdo->prepare("SELECT * FROM factura_items WHERE factura_id = ? ORDER BY id");
$stmtItems->execute([$id]);
$items = $stmtItems->fetchAll();

$viewMode = $_GET['view'] ?? 'pdf';

// ── Vista HTML ──
if ($viewMode === 'html') {
    $pageTitle = 'Factura ' . $f['numero'];
    $type = 'invoice';
    $doc  = $f;
    require_once __DIR__ . '/../../includes/header.php';
    ?>
    <div class="mb-3">
        <a href="list.php" class="btn btn-outline-secondary">&larr; Volver</a>
        <a href="view.php?id=<?= $id ?>" class="btn btn-primary"><i class="bi bi-file-earmark-word"></i> Descargar DOCX</a>
        <a href="view.php?id=<?= $id ?>&pdf=1" class="btn btn-success"><i class="bi bi-file-earmark-pdf"></i> Descargar PDF</a>
    </div>
    <div class="card">
        <div class="card-body">
            <?php require __DIR__ . '/../../includes/document_template.php'; ?>
        </div>
    </div>
    <?php require_once __DIR__ . '/../../includes/footer.php';
    exit;
}

// ── Generar DOCX + PDF ─────────────────────────────────
$generator = new DocxGenerator($f, $items, 'invoice');
$docxPath  = $generator->generate();

$downloadPdf = isset($_GET['pdf']);

if ($downloadPdf) {
    $pdfPath = DocxGenerator::docxToPdf($docxPath);
    if ($pdfPath && file_exists($pdfPath)) {
        header('Content-Type: application/pdf');
        header('Content-Disposition: inline; filename="' . basename($pdfPath) . '"');
        readfile($pdfPath);
        exit;
    }
}

header('Content-Type: application/vnd.openxmlformats-officedocument.wordprocessingml.document');
header('Content-Disposition: attachment; filename="' . basename($docxPath) . '"');
readfile($docxPath);

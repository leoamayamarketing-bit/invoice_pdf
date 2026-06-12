<?php
/**
 * Configuración de la empresa
 */

$pageTitle = 'Mi Empresa';
require_once __DIR__ . '/../includes/header.php';
require_once __DIR__ . '/../config/database.php';
require_once __DIR__ . '/../includes/functions.php';

$pdo  = getDB();
$empresa = $pdo->query("SELECT * FROM empresas LIMIT 1")->fetch();

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $data = [
        'nombre'         => $_POST['nombre'],
        'cuit'           => $_POST['cuit'],
        'condicion_iva'  => $_POST['condicion_iva'],
        'direccion'      => $_POST['direccion'],
        'ciudad'         => $_POST['ciudad'],
        'provincia'      => $_POST['provincia'],
        'telefono'       => $_POST['telefono'],
        'email'          => $_POST['email'],
        'website'        => $_POST['website'] ?? '',
        'logo'           => $_POST['logo'] ?? 'assets/img/logo.png',
    ];

    // Logo upload
    if (!empty($_FILES['logo_file']['name'])) {
        $uploadDir = __DIR__ . '/../assets/img/';
        if (!is_dir($uploadDir)) mkdir($uploadDir, 0755, true);
        $ext = pathinfo($_FILES['logo_file']['name'], PATHINFO_EXTENSION);
        $filename = 'logo_' . time() . '.' . $ext;
        move_uploaded_file($_FILES['logo_file']['tmp_name'], $uploadDir . $filename);
        $data['logo'] = 'assets/img/' . $filename;
    }

    if ($empresa) {
        $stmt = $pdo->prepare("UPDATE empresas SET nombre=?, cuit=?, condicion_iva=?, direccion=?, ciudad=?, provincia=?, telefono=?, email=?, website=?, logo=? WHERE id=?");
        $stmt->execute([...array_values($data), $empresa['id']]);
    } else {
        $stmt = $pdo->prepare("INSERT INTO empresas (nombre, cuit, condicion_iva, direccion, ciudad, provincia, telefono, email, website, logo) VALUES (?,?,?,?,?,?,?,?,?,?)");
        $stmt->execute(array_values($data));
    }

    redirect('empresa.php');
}
?>

<h1><i class="bi bi-building"></i> Mi Empresa</h1>
<hr>

<form method="POST" enctype="multipart/form-data" class="row g-3">
    <div class="col-md-6">
        <label class="form-label">Nombre / Razón Social</label>
        <input type="text" name="nombre" class="form-control" value="<?= h($empresa['nombre'] ?? '') ?>" required>
    </div>
    <div class="col-md-3">
        <label class="form-label">CUIT</label>
        <input type="text" name="cuit" class="form-control" value="<?= h($empresa['cuit'] ?? '') ?>" required>
    </div>
    <div class="col-md-3">
        <label class="form-label">Condición IVA</label>
        <select name="condicion_iva" class="form-select">
            <option value="IVA Responsable Inscripto" <?= isset($empresa['condicion_iva']) && $empresa['condicion_iva'] === 'IVA Responsable Inscripto' ? 'selected' : '' ?>>IVA Responsable Inscripto</option>
            <option value="IVA Sujeto Exento" <?= isset($empresa['condicion_iva']) && $empresa['condicion_iva'] === 'IVA Sujeto Exento' ? 'selected' : '' ?>>IVA Sujeto Exento</option>
            <option value="Monotributista" <?= isset($empresa['condicion_iva']) && $empresa['condicion_iva'] === 'Monotributista' ? 'selected' : '' ?>>Monotributista</option>
        </select>
    </div>
    <div class="col-md-6">
        <label class="form-label">Dirección</label>
        <input type="text" name="direccion" class="form-control" value="<?= h($empresa['direccion'] ?? '') ?>">
    </div>
    <div class="col-md-3">
        <label class="form-label">Ciudad</label>
        <input type="text" name="ciudad" class="form-control" value="<?= h($empresa['ciudad'] ?? '') ?>">
    </div>
    <div class="col-md-3">
        <label class="form-label">Provincia</label>
        <input type="text" name="provincia" class="form-control" value="<?= h($empresa['provincia'] ?? '') ?>">
    </div>
    <div class="col-md-4">
        <label class="form-label">Teléfono</label>
        <input type="text" name="telefono" class="form-control" value="<?= h($empresa['telefono'] ?? '') ?>">
    </div>
    <div class="col-md-4">
        <label class="form-label">Email</label>
        <input type="email" name="email" class="form-control" value="<?= h($empresa['email'] ?? '') ?>">
    </div>
    <div class="col-md-4">
        <label class="form-label">Website</label>
        <input type="text" name="website" class="form-control" value="<?= h($empresa['website'] ?? '') ?>">
    </div>
    <div class="col-md-6">
        <label class="form-label">Logo (URL o subida)</label>
        <input type="text" name="logo" class="form-control" value="<?= h($empresa['logo'] ?? 'assets/img/logo.png') ?>" placeholder="Ruta del logo">
    </div>
    <div class="col-md-6">
        <label class="form-label">&nbsp;</label>
        <input type="file" name="logo_file" class="form-control" accept="image/*">
    </div>
    <div class="col-12">
        <button type="submit" class="btn btn-primary btn-lg"><i class="bi bi-save"></i> Guardar</button>
    </div>
</form>

<?php require_once __DIR__ . '/../includes/footer.php'; ?>

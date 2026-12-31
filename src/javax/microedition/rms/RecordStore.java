package javax.microedition.rms;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.nio.file.StandardCopyOption;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/** Record stores persisted as files in %APPDATA%\MunkikisCastles. */
public class RecordStore {
    private static final Path DIR = Paths.get(
            System.getenv().getOrDefault("APPDATA", System.getProperty("user.home")), "MunkikisCastles");

    private final Path file;
    private final List<byte[]> records = new ArrayList<>();

    private RecordStore(Path file) { this.file = file; }

    private static Path path(String name) { return DIR.resolve(name + ".rms"); }

    public static RecordStore openRecordStore(String name, boolean create) throws RecordStoreException {
        RecordStore rs = new RecordStore(path(name));
        try {
            if (Files.exists(rs.file)) {
                DataInputStream in = new DataInputStream(new ByteArrayInputStream(Files.readAllBytes(rs.file)));
                for (int n = in.readInt(); n > 0; n--) {
                    byte[] b = new byte[in.readInt()];
                    in.readFully(b);
                    rs.records.add(b);
                }
            } else if (create) {
                rs.save();
            } else {
                throw new RecordStoreNotFoundException(name);
            }
        } catch (IOException e) {
            throw new RecordStoreException(e.toString());
        }
        return rs;
    }

    public static void deleteRecordStore(String name) throws RecordStoreException {
        try {
            if (!Files.deleteIfExists(path(name))) throw new RecordStoreNotFoundException(name);
        } catch (IOException e) {
            throw new RecordStoreException(e.toString());
        }
    }

    public int addRecord(byte[] data, int offset, int len) throws RecordStoreException {
        records.add(Arrays.copyOfRange(data, offset, offset + len));
        save();
        return records.size();
    }

    public byte[] getRecord(int id) throws RecordStoreException {
        if (id < 1 || id > records.size()) throw new InvalidRecordIDException();
        return records.get(id - 1).clone();
    }

    public int getNumRecords() { return records.size(); }

    public void closeRecordStore() {}

    private void save() throws RecordStoreException {
        try {
            ByteArrayOutputStream bytes = new ByteArrayOutputStream();
            DataOutputStream out = new DataOutputStream(bytes);
            out.writeInt(records.size());
            for (byte[] r : records) {
                out.writeInt(r.length);
                out.write(r);
            }
            Files.createDirectories(DIR);
            Path tmp = file.resolveSibling(file.getFileName() + ".tmp");
            Files.write(tmp, bytes.toByteArray());
            Files.move(tmp, file, StandardCopyOption.REPLACE_EXISTING, StandardCopyOption.ATOMIC_MOVE);
        } catch (IOException e) {
            throw new RecordStoreException(e.toString());
        }
    }
}

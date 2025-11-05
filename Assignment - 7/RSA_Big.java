// Author: Ashish Bhambure | WCE Sangli | LY CSE
// Title: RSA Algorithm using BigInteger (500-digit primes)

import java.math.BigInteger;
import java.security.SecureRandom;
import java.util.Scanner;

public class RSA_Big {
    public static void main(String[] args) {
        SecureRandom random = new SecureRandom();

        // 1️⃣ Generate two large prime numbers (≈500 bits each)
        BigInteger p = new BigInteger("71718554796782365256405396880514050581199636929449257379071023170636679490611085587693221464973244641350052888230768887066004940356109517887936381525806013999958584539324505842962757311401867417871753671353107772165639436579964258268323953893600398839370918348915855706569829857247222937864422804958128124158715433308645233530672850515283935413423265408025084899753587429989956363835460434511712587962364510822087811827028469550076689951697544334466155527441720459324112162397675285710930299919924777\r\n" + //
                        "");

        BigInteger q = new BigInteger("71718554796782365256405396880514050581199636929449257379071023170636679490611085587693221464973244641350052888230768887066004940356109517887936381525806013999958584539324505842962757311401867417871753671353107772165639436579964258268323953893600398839370918348915855706569829857247222937864422804958128124158715433308645233530672850515283935413423265408025084899753587429989956363835460434511712587962364510822087811827028469550076689951697544334466155527441720459324112162397675285710930299919924777\r\n" + //
                        "");

        // 2️⃣ Compute modulus n = p * q
        BigInteger n = p.multiply(q);

        // 3️⃣ Compute Euler's Totient φ(n) = (p-1)*(q-1)
        BigInteger phi = (p.subtract(BigInteger.ONE)).multiply(q.subtract(BigInteger.ONE));

        // 4️⃣ Choose public exponent e such that gcd(e, phi) = 1
        BigInteger e;
        do {
            e = new BigInteger(1024, random); // random large e
        } while ( (e.compareTo(BigInteger.ONE) <= 0) || (e.compareTo(phi) >= 0) || !e.gcd(phi).equals(BigInteger.ONE) );

        // 5️⃣ Compute private exponent d = e^(-1) mod phi
        BigInteger d = e.modInverse(phi);

        // Display keys
        System.out.println("🔹 Public Key (e, n):");
        System.out.println("e = " + e);
        System.out.println("n = " + n);
        System.out.println("\n🔹 Private Key (d, n):");
        System.out.println("d = " + d);
        System.out.println("n = " + n);

        // 6️⃣ Take plaintext message from user
        Scanner sc = new Scanner(System.in);
        System.out.print("\nEnter a message (integer only): ");
        BigInteger message = sc.nextBigInteger();

        // 7️⃣ Encrypt: c = (m^e) mod n
        BigInteger cipher = message.modPow(e, n);
        System.out.println("\nEncrypted Ciphertext: " + cipher);

        // 8️⃣ Decrypt: m = (c^d) mod n
        BigInteger decrypted = cipher.modPow(d, n);
        System.out.println("Decrypted Message: " + decrypted);

        sc.close();
    }
}

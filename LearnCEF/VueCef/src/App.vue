<script setup lang="ts">
  import {ref,computed} from 'vue'
  interface StuffApi {
    doStuff(
      text:string,
      accept:(result: boolean) => void,
      resolve:(msg:string) => void
    ) : void;
  }
  const StuffApi = window as unknown as StuffApi;

  function doStuff(text:string): Promise<boolean>{
    return new Promise<boolean>((accept, resolve) => StuffApi.doStuff(text, accept, resolve));
  }
  const powerLevel = ref<number | null>(null)
  const inProgress = ref(false)
  const powerLevelNorm = computed(() => powerLevel.value ?? 0)

  async function quest(text:string): Promise<void> {
      powerLevel.value = await doStuff(text) ? <number>powerLevel.value + 1: <number> powerLevel.value
  }

  async function doSomeStuff() {
    inProgress.value = true;
    powerLevel.value = 0;
    try {
      await quest("Q1");
      await quest("Q2");
      await quest("Q3");
      await quest("Q4");
      await quest("Q5");
    }
    catch {
      powerLevel.value = null
    }
    finally{
      inProgress.value = false;
    }
  }

</script>
<template>
  <v-app>
    <v-main>
      <v-container width="1024">
        <h2 class="mb-2 ml-4">Take the test</h2>
        <input type="file" name="dialog moj" id="12">
        <v-card title="Power Level" >
          <div class="ma-5">
            <v-progress-linear
              v-model="powerLevelNorm"
              color="blue-darken-3"
              :indeterminate="powerLevel === null"
              :stream="inProgress"
              rounded
              max="5"
              height="10px"
            ></v-progress-linear>
          </div>
        </v-card>
        <div class="d-flex justify-center mt-3">
          <v-btn color="purple" @click="doSomeStuff" size="x-large">Click me</v-btn>
        </div>
      </v-container>
    </v-main>
  </v-app>
</template>

<style scoped>
  .price{
    font-size: 20px;
    font-weight: bold;
    padding-right: 20px;
  }
</style>



<!-- <script setup lang="ts">
  import {ref,computed} from 'vue'
  interface Item {
    name: string;
    price: number;
  }

  const inventory: Item[] = [
    { name: "Laptop 15.6\"", price: 3499 },
    { name: "Mysz bezprzewodowa", price: 89 },
    { name: "Klawiatura mechaniczna", price: 299 },
    { name: "Monitor 24\"", price: 799 },
    { name: "Słuchawki nauszne", price: 249 },
    { name: "Mikrofon USB", price: 199 },
    { name: "Podkładka pod mysz XL", price: 59 },
    { name: "Dysk SSD 1TB", price: 399 },
    { name: "Kabel HDMI 2m", price: 29 },
    { name: "Hub USB 4-portowy", price: 79 },
  ];

  interface Entry {
    item: Item;
    quantity: number;
  }

  const entries = ref<Entry[]>([]);

  function addItem() {
    entries.value.push({item: inventory[0], quantity: 1})
  }

  function removeItem(i: number) {
    entries.value.splice(i, 1)
  }

  const total = computed(() => 
    entries.value.reduce((sum, entry)=> sum + entry.item.price * entry.quantity, 0)
  )
  const mb = ref<string>('null');

  function doSomeStuff() {
    interface StuffApi {
      doStuff(
        text:string,
        accept:(result: boolean) => void,
        reject:(msg:string) => void
      ) : void;
    }
    const StuffApi = window as unknown as StuffApi;
    StuffApi.doStuff("something something :D",
      (btn) => {mb.value = btn ? "YES" : "NO"},
      (msg) => {mb.value = msg}
    );
  }

</script>

<template>
  <v-app>
    <v-main>
      <v-container width="1024">
        <h2 class="mb-2 ml-4">My shopping cart</h2>
        <v-card class="mb-3 pa-3 pt-5">
          <v-row v-for="(entry,i) in entries" align="center">
            <v-col cols="1">
              <v-btn icon="mdi-trash-can" size="small" variant="text" color="red" @click="removeItem(i)"></v-btn>
            </v-col>
            <v-col cols="7">
              <v-autocomplete
                color="primary"
                variant="outlined"
                :items="inventory"
                hide-details
                density="compact"
                item-title="name"
                label="Item"
                v-model="entry.item"
                return-object
              ></v-autocomplete>
            </v-col>
            <v-col cols="2" >
              <v-number-input
                color="primary"
                variant="outlined"
                hide-details
                density="compact"
                label="Quantity"
                control-variant="stacked"
                v-model="entry.quantity"
                :min="1"
              ></v-number-input>
            </v-col>
            <v-col cols="2" class="d-flex justify-end">
              <p class="price">${{ (entry.item.price * entry.quantity).toFixed(2) }}</p>
            </v-col>
          </v-row>
          <v-row align="center">
            <v-col cols="10" class="d-flex justify-end">
              <p class="price">Total: </p>
            </v-col>
            <v-col cols="2" class="d-flex justify-end">
              <p class="price">${{ total.toFixed(2) }} </p>
            </v-col>
          </v-row>
        </v-card>
        <div class="d-flex justify-end">
          <v-btn @click="addItem">
            ADD
          </v-btn>
        </div>
        <div class="d-flex justify-end">
          <v-btn color="green" @click="doSomeStuff">
            <p class="price">{{mb}} </p>
          </v-btn>
        </div>
      </v-container>
    </v-main>
  </v-app>
</template>

<style scoped>
  .price{
    font-size: 20px;
    font-weight: bold;
    padding-right: 20px;
  }
</style> -->
